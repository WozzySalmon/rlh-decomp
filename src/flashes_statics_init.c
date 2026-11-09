/* flashes_statics_init 0x1be468: UNCHECKED (match_check.py: NO MATCH, 25 words differ, ours 41 words, original 35; the first loop is right, in the other three the original loads -1 inside the loop and has no loop-head padding). the static constructor of the particle and flash arrays: counting loops over 1024, 128, 256 and 16 objects (burst_particles, burst_alt_particles, particle_bursts, flash_records by their sizes; inferred) whose constructors were emptied, so only the loops (each body a few compiler padding nops) are left (inferred). */
#include "burst.h"

void flashes_statics_init(void)
{
    int i;
    int j;
    int k;
    int m;

    for (i = 1023; i != -1; i--)
        ;
    for (j = 127; j != -1; j--)
        ;
    for (k = 255; k != -1; k--)
        ;
    for (m = 15; m != -1; m--)
        ;
}
