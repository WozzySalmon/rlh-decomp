/* effect_stop 0x17d840: UNCHECKED (match_check.py: NO MATCH, 19 words differ, ours 56 words, original 52; the last
 * call is a tail call (j) in ours where the original calls it (jal) and returns, and GCC moves the reload of
 * instance->next into the unlink's else arm where the original reloads it at the join. Returning
 * effect_instance_free's result gives the original's ending (15 words off then), but it needs both functions
 * declared to return a value, which creature_extinguish (built seeing effect_stop return nothing) contradicts;
 * bfg_glow on the other hand comes from 51 to 2 words off when it sees a value (inferred: the original's files saw
 * different declarations, as with mem_free_tracked); 2026-11-20: was a forced match, its two empty asms dropped by
 * the owner's rule of 2026-11-19). The forced match's notes: the if writes prev != 0 first (beql on prev == 0 to
 * the out-of-line store of effect_system.active), an empty memory barrier stops GCC's global CSE hoisting the
 * join's instance->next load into the unlink, and a barrier after effect_instance_free keeps the call a jal.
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
    if (instance->next != 0)
        instance->next->prev = instance->prev;
    instance->prev = 0;
    effect_instance_free(instance);
}
