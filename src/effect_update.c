/* effect_update 0x17f120: byte for byte the original's (match_check.py: MATCH, 2026-11-12, effect_solo_emitter is
 * the file's own gp-relative global (OWN), prev is cleared inside the emitters loop rather than at entry, the
 * spawn range is negated from one load, and the freed emitter's unlink tests prev != 0 with the head store as the
 * else arm).
 * Advances one effect by the step: steps its particles (the size scaled by the effect's scale; ended ones freed),
 * then each emitter (spawning particles, or counting its timer down); an emitter whose timer ran out starts over
 * with a new random timer when its definition says so, else is freed (verified). */
#include "effect.h"

OWN(0x410028, int effect_solo_emitter);   /* effect.h names it */

void effect_update(EffectInstance *instance, float step)
{
    Particle *p, *next_particle;
    EmitterRun *e, *next, *prev;
    EmitterDef *def;
    float spread[4] __attribute__((aligned(16)));

    for (p = instance->particles; p != 0; p = next_particle) {
        next_particle = p->next;
        particle_step(p, step);
        p->size = p->size * instance->scale;
        if (p->life <= 0.0f)
            particle_free(p);
    }
    e = instance->emitters;
    prev = 0;
    for (; e != 0; e = next) {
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
                spread[1] = -spread[0];
                __asm__ __volatile__(
                    "lqc2 $vf1, %0\n\t"
                    "vrnext.x $vf2, R\n\t"
                    "vsubw.x $vf2, $vf2, $vf0\n\t"
                    "vsuby.x $vf1, $vf1, $vf1\n\t"
                    "vmulx.x $vf3, $vf1, $vf2\n\t"
                    "vaddy.x $vf3, $vf3, $vf1\n\t"
                    "sqc2 $vf3, %0"
                    : "=m"(*(Vec4f *)spread) : "0"(*(Vec4f *)spread));
                e->timer_a = def->base + spread[0];
                e->timer_b = e->timer_a;
                continue;   /* the original leaves prev as it was here */
            }
            emitter_free(e);
            if (prev != 0)
                prev->next = next;
            else
                instance->emitters = next;
        } else {
            prev = e;
        }
    }
}
