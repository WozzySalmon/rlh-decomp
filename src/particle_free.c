/* particle_free 0x17e1c0: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since particle_live is
 * the file's own gp-relative float and the free-list head is stored through a struct Particle ** view, whose alias
 * set puts the particle clear, the next store and the head store in the original's order).
 * Unlinks a particle from its instance's list and puts it on the free list; the live count
 * (a float) drops by 1 (verified). */
#include "effect.h"

OWN(0x410014, float particle_live);   /* effect.h names it */

void particle_free(Particle *particle)
{
    *particle->prev_link = particle->next;
    if (particle->next != 0)
        particle->next->prev_link = particle->prev_link;
    particle_live = particle_live - 1.0f;
    particle->prev_link = 0;
    particle->next = effect_system.particle_free;
    /* effect_system.particle_free is a Particle *: spelled without `struct`, as effect.h has it, its alias set
     * differs from Particle's own fields' (struct Particle *), the two stores stop conflicting and the
     * scheduler emits them in the other order (verified). */
    *(struct Particle **)&effect_system.particle_free = particle;
}
