/* particle_free 0x17e1c0: unlinks a particle from its instance's list and puts it on the free list; the live count
 * (a float) drops by 1 (verified). */
#include "effect.h"

void particle_free(Particle *particle)
{
    Particle **link = particle->prev_link;

    *link = particle->next;
    if (particle->next != 0)
        particle->next->prev_link = link;
    particle_live = particle_live - 1.0f;
    particle->prev_link = 0;
    particle->next = effect_system.particle_free;
    effect_system.particle_free = particle;
}
