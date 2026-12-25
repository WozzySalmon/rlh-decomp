/* particle_burst_set_colour 0x1bd108: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the
 * change decomp-permuter found (its comment in the code)).
 * Copies a 16-byte colour (colour) into every particle of a live burst (index up to 256, stamp nonzero, count above
 * 0; inferred from the words).
 *
 * The copies are the 8-word ldl/ldr/sdl/sdr pair. The count is tested once, before the loop (blez), and
 * again at its foot, so the body is a do ... while. `b` is the loop's own name for the burst: the original
 * keeps it in a second register (a0) while the checks above use the pointer it was copied from (v1), so the
 * source repeats the assignment (verified: the copy `move a0,v1` and the loop's loads off a0). */
#include "burst.h"

void particle_burst_set_colour(int index, Vec4f *colour)
{
    int i;
    ParticleBurst *burst;
    ParticleBurst *b;

    if ((unsigned int)index < 257) {
        burst = &particle_bursts[index];
        /* the counter is cleared inside the test too: that puts its zero and the burst pointer's copy in the
         * original's order (decomp-permuter, 2026-11-10) */
        if (burst->stamp != 0 && burst->count > (i = 0)) {
            i = 0;
            b = burst;
            do {
                b = burst;
                b->particles[i].colour = *colour;
                i++;
            } while (i < b->count);
        }
    }
}
