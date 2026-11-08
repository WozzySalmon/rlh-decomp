/* particle_alloc 0x17e0f8: a particle from the free list; with none free, a pseudo-randomly chosen one of the pool is freed and returned zeroed, and the free list is emptied (verified). */
#include "effect.h"
#include "system.h"

Particle *particle_alloc(void)
{
    Particle *p = effect_system.particle_free;
    int i, n;
    unsigned int *w;

    if (p != 0) {
        effect_system.particle_free = p->next;
        return p;
    }
    particle_random_seed = particle_random_seed * 0x75bcd15 + 0x3ade68b1;
    n = effect_system.particle_count * (particle_random_seed & 0xffff);
    if (n < 0)
        n += 0xffff;
    particle_free(effect_system.particle_pool + (n >> 16));
    p = effect_system.particle_free;
    effect_system.particle_free = 0;
    if (p != 0) {
        w = (unsigned int *)p;
        for (i = 0; i < 24; i++)
            w[i] = 0;
    }
    return p;
}
