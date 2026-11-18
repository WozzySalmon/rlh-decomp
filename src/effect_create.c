/* effect_create 0x17d610: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the instance's
 * flag bits are one 64-bit bitfield word (ld/sd, a local struct), the identity matrix is VU0's vmr32/sqc2, and the
 * stores to scale, emitters, particles, the old list head's prev and the new next are untyped (a union/cast),
 * which orders GCC's schedule like the original's).
 * Makes a live effect from the definition with this name: an identity matrix, scale 1, one running emitter per
 * part (its timers a random share of the emitter's range from VU0's R register), linked first in the active list.
 * Returns its handle, or 0 (unknown name, no free record). */
#include "effect.h"

/* the instance's last 8 bytes (+0x68..+0x6f) as the original reads them: one 64-bit word (verified: ld/sd) */
typedef struct EffectTail {
    unsigned long long section : 32;
    unsigned long long generation : 16;
    unsigned long long in_frame : 1;
    unsigned long long prev_valid : 1;
    unsigned long long no_section : 1;
    unsigned long long rest : 13;
} EffectTail;

/* an untyped float/int word: the original stores the instance's scale and its two list heads without a field type, so
 * GCC's alias sets order those stores before the 64-bit loads below, as the original (inferred from the schedule) */
typedef union EffU { float f; int i; } EffU;

int effect_create(const char *name, int section)
{
    EffectDef *def = effect_find(name);
    EffectInstance *instance;
    EffectTail *tail;
    int i;

    if (def == 0)
        return 0;
    instance = effect_instance_alloc();
    if (instance == 0)
        return 0;
    __asm__ __volatile__(
        "vmr32.xyzw $vf1, $vf0\n\t"
        "vmr32.xyzw $vf2, $vf1\n\t"
        "vmr32.xyzw $vf3, $vf2\n\t"
        "sqc2 $vf3, 0(%0)\n\t"
        "sqc2 $vf2, 16(%0)\n\t"
        "sqc2 $vf1, 32(%0)\n\t"
        "sqc2 $vf0, 48(%0)"
        : : "r"(instance->matrix) : "memory");
    /* nudge: untyped stores to emitters, scale and particles (+0x54, +0x50, +0x58): typed field stores let GCC
     * move the 64-bit load below above them (inferred) */
    *(int *)&instance->emitters = 0;
    ((EffU *)&instance->scale)->f = 1.0f;
    *(int *)&instance->particles = 0;
    tail = (EffectTail *)&instance->section;
    tail->in_frame = def->flags & 1;
    tail->prev_valid = 0;
    tail->section = section;
    tail->no_section = section == -1;
    for (i = 0; i < def->part_count; i++) {
        EffectPart *part = &def->parts[i];
        EmitterDef *emitter = effect_emitter_def_by_index(part->emitter);
        ParticleDef *particle;
        EmitterRun *run;
        float spread[4] __attribute__((aligned(16)));
        float timer;
        float range;

        if (emitter == 0)
            continue;
        particle = effect_particle_def_by_index(part->particle);
        if (particle == 0)
            continue;
        run = emitter_run_init();
        if (run == 0)
            continue;
        run->particle = particle;
        /* a random number in [-range, range): VU0's R register (vrnext), as the original */
        range = emitter->range;
        spread[0] = range;
        run->def = emitter;
        spread[1] = -range;
        __asm__ __volatile__(
            "lqc2 $vf1, %0\n\t"
            "vrnext.x $vf2, R\n\t"
            "vsubw.x $vf2, $vf2, $vf0\n\t"
            "vsuby.x $vf1, $vf1, $vf1\n\t"
            "vmulx.x $vf3, $vf1, $vf2\n\t"
            "vaddy.x $vf3, $vf3, $vf1\n\t"
            "sqc2 $vf3, %0"
            : "=m"(*(Vec4f *)spread) : "0"(*(Vec4f *)spread));
        timer = emitter->base + spread[0];
        run->zero = 0;
        run->next = instance->emitters;
        instance->emitters = run;
        run->timer_a = timer;
        run->timer_b = timer;
    }
    /* nudge: untyped stores to the old head's prev and the new one's next (+0x60, +0x5c): the original reloads
     * effect_system.active after the first one, which a typed store lets GCC skip (inferred) */
    if (effect_system.active != 0)
        *(EffectInstance **)&effect_system.active->prev = instance;
    *(EffectInstance **)&instance->next = effect_system.active;
    instance->prev = 0;
    effect_system.active = instance;
    return effect_handle_from_ptr(instance);
}
