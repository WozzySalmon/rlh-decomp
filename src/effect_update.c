/* effect_update 0x17f120: advances one effect by the step: steps its particles (the size scaled by the effect's scale; ended ones freed), then each emitter (spawning particles, or counting its timer down); an emitter whose timer ran out starts over with a new random timer when its definition says so, else is freed (verified). */
#include "effect.h"

void effect_update(EffectInstance *instance, float step)
{
    Particle *p, *next_particle;
    EmitterRun *e, *next, *prev = 0;
    EmitterDef *def;
    float spread[4] __attribute__((aligned(16)));

    for (p = instance->particles; p != 0; p = next_particle) {
        next_particle = p->next;
        particle_step(p, step);
        p->size = p->size * instance->scale;
        if (p->life <= 0.0f)
            particle_free(p);
    }
    for (e = instance->emitters; e != 0; e = next) {
        next = e->next;
        if (effect_solo_emitter < 0 || e->def == effect_system.emitter_defs + effect_solo_emitter)
            emitter_spawn(e, step, instance);
        else
            e->timer_a = e->timer_a - step;
        if (e->timer_a <= 0.0f) {
            def = e->def;
            if (def->flags & 2) {
                /* a random number in [-range, range): VU0's R register, as effect_create */
                spread[0] = def->range;
                spread[1] = -def->range;
                __asm__ __volatile__(
                    "lqc2 $vf1, %0\n\t"
                    "vrnext.x $vf2, R\n\t"
                    "vsubw.x $vf2, $vf2, $vf0\n\t"
                    "vsuby.x $vf1, $vf1, $vf1\n\t"
                    "vmulx.x $vf3, $vf1, $vf2\n\t"
                    "vaddy.x $vf3, $vf3, $vf1\n\t"
                    "sqc2 $vf3, %0"
                    : "+m"(spread));
                e->timer_a = def->base + spread[0];
                e->timer_b = e->timer_a;
                continue;   /* the original leaves prev as it was here */
            }
            emitter_free(e);
            if (prev == 0)
                instance->emitters = next;
            else
                prev->next = next;
        } else {
            prev = e;
        }
    }
}
