/* particle_burst_set_colour 0x1bd108: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 33 words, original 33; same code with the burst pointer and the loop counter in swapped registers, the original copying the pointer to a0). copies a 16-byte colour (vec4) into every particle of a live burst (index up to 256, stamp nonzero, count above 0; inferred from the words). */
#include "burst.h"

void particle_burst_set_colour(int index, Vec4f *colour)
{
    int i;
    ParticleBurst *burst;

    if ((unsigned int)index < 257) {
        burst = &particle_bursts[index];
        if (burst->stamp != 0 && burst->count > 0) {
            for (i = 0; i < burst->count; i++)
                burst->particles[i].vec4 = *colour;
        }
    }
}
