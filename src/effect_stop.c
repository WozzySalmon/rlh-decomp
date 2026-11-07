/* effect_stop 0x17d840: frees a live effect's emitters (and, with bit 0 of the flags, its particles); once no particles remain, unlinks the effect from the active list and frees it. */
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
    if (instance->prev == 0)
        effect_system.active = instance->next;
    else
        instance->prev->next = instance->next;
    if (instance->next != 0)
        instance->next->prev = instance->prev;
    instance->prev = 0;
    effect_instance_free(instance);
}
