/* particle_burst_set_colour 0x1bd108: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 33 words, original 33; the loop counter's zero and the copy of the burst pointer into the loop's base register are emitted in the opposite order: the original fills the count test's delay slot with `i = 0` and copies the pointer after it, ours copies first). Copies a 16-byte colour (vec4) into every particle of a live burst (index up to 256, stamp nonzero, count above 0; inferred from the words).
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
        if (burst->stamp != 0 && burst->count > 0) {
            i = 0;
            b = burst;
            do {
                b = burst;
                b->particles[i].vec4 = *colour;
                i++;
            } while (i < b->count);
        }
    }
}
