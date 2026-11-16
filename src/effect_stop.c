/* effect_stop 0x17d840: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the if writes prev
 * != 0 first (beql on prev == 0 to the out-of-line store of effect_system.active), an empty memory barrier stops
 * GCC's global CSE hoisting the join's instance->next load into the unlink, and a barrier after
 * effect_instance_free keeps the call a jal).
 * Frees a live effect's emitters (and, with bit 0 of the flags, its particles); once no particles remain, unlinks
 * the effect from the active list and frees it. */
#include "effect.h"

void effect_stop(int handle, int particles_too)
{
    EffectInstance *instance = effect_ptr_from_handle(handle);
    Particle *particle;
    EmitterRun *emitter, *next_emitter;

    if (instance == 0)
        return;
    if (particles_too & 1) {
        particle = instance->particles;
        while (particle != 0) {
            Particle *next = particle->next;
            particle_free(particle);
            particle = next;
        }
    }
    emitter = instance->emitters;
    while (emitter != 0) {
        next_emitter = emitter->next;
        emitter_free(emitter);
        emitter = next_emitter;
    }
    instance->emitters = 0;
    if (instance->particles != 0)
        return;
    if (instance->prev != 0)
        instance->prev->next = instance->next;
    else
        effect_system.active = instance->next;
    /* The original reloads instance->next at the join; without a barrier GCC's
     * global CSE hoists it into the unlink's else arm (verified: match_check). */
    asm volatile("" ::: "memory");
    if (instance->next != 0)
        instance->next->prev = instance->prev;
    instance->prev = 0;
    effect_instance_free(instance);
    asm volatile("" ::: "memory");   /* the original calls it and returns; keep the jal */
}
