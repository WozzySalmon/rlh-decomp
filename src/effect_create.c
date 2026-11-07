/* effect_create 0x17d610: makes a live effect from the definition with this name: an identity matrix, scale 1, one running emitter per part (its timers a random share of the emitter's range from VU0's R register), linked first in the active list. Returns its handle, or 0 (unknown name, no free record). */
#include "effect.h"

int effect_create(const char *name, int section)
{
    EffectDef *def = effect_find(name);
    EffectInstance *instance;
    int i;

    if (def == 0)
        return 0;
    instance = effect_instance_alloc();
    if (instance == 0)
        return 0;
    for (i = 0; i < 16; i++)
        instance->matrix[i] = 0.0f;
    instance->matrix[0] = 1.0f;
    instance->matrix[5] = 1.0f;
    instance->matrix[10] = 1.0f;
    instance->matrix[15] = 1.0f;
    instance->emitters = 0;
    instance->scale = 1.0f;
    instance->particles = 0;
    instance->flags = (instance->flags & ~1) | (def->flags & 1);
    instance->flags &= ~2;
    instance->section = section;
    instance->flags = (instance->flags & ~4) | ((section == -1) << 2);
    for (i = 0; i < def->part_count; i++) {
        EmitterDef *emitter = effect_emitter_def_by_index(def->parts[i].emitter);
        ParticleDef *particle;
        EmitterRun *run;
        float spread[4] __attribute__((aligned(16)));
        float timer;

        if (emitter == 0)
            continue;
        particle = effect_particle_def_by_index(def->parts[i].particle);
        if (particle == 0)
            continue;
        run = emitter_run_init();
        if (run == 0)
            continue;
        run->particle = particle;
        run->def = emitter;
        /* a random number in [-range, range): VU0's R register (vrnext), as the original */
        spread[0] = emitter->range;
        spread[1] = -emitter->range;
        __asm__ __volatile__(
            "lqc2 $vf1, %0\n\t"
            "vrnext.x $vf2, R\n\t"
            "vsubw.x $vf2, $vf2, $vf0\n\t"
            "vsuby.x $vf1, $vf1, $vf1\n\t"
            "vmulx.x $vf3, $vf1, $vf2\n\t"
            "vaddy.x $vf3, $vf3, $vf1\n\t"
            "sqc2 $vf3, %0"
            : "+m"(spread));
        timer = emitter->base + spread[0];
        run->zero = 0;
        run->next = instance->emitters;
        instance->emitters = run;
        run->timer_a = timer;
        run->timer_b = timer;
    }
    if (effect_system.active == 0) {
        instance->next = 0;
    } else {
        effect_system.active->prev = instance;
        instance->next = effect_system.active;
    }
    instance->prev = 0;
    effect_system.active = instance;
    return effect_handle_from_ptr(instance);
}
