/* effect_stop 0x17d840: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since its unlinking is an
 * inline helper handed the pointer's address, and it is built as C++, and it is built as C++).
 * Frees a live effect's emitters (and, with bit 0 of the flags, its particles); once no particles remain, unlinks
 * the effect from the active list and frees it. */
#define BUILT_AS_CXX
#include "effect.h"

/* Takes an effect off the active list. It is handed the pointer's address
 * (a C++ reference, inferred): that is what keeps effect_stop's last call an
 * ordinary call. */
static inline void effect_unlink(EffectInstance **slot)
{
    EffectInstance *instance = *slot;

    if (instance->prev != 0)
        instance->prev->next = instance->next;
    else
        effect_system.active = instance->next;
    if (instance->next != 0)
        instance->next->prev = instance->prev;
    instance->prev = 0;
}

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
    effect_unlink(&instance);
    effect_instance_free(instance);
}
