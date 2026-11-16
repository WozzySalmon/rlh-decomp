/* particle_burst_move 0x1bd190: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * adds an offset to the position of every particle of a live burst (index up to 256, stamp nonzero, count above 0;
 * inferred from the words). */
#include "burst.h"

void particle_burst_move(int index, RwV3d *delta)
{
    ParticleBurst *burst;
    BurstParticle *particle;
    int count;

    if ((unsigned int)index < 257) {
        burst = &particle_bursts[index];
        if (burst->stamp != 0 && burst->count > 0) {
            count = burst->count;
            particle = burst->particles;
            do {
                particle->position.x += delta->x;
                particle->position.y += delta->y;
                particle->position.z += delta->z;
                particle++;
                count--;
            } while (count != 0);
        }
    }
}
