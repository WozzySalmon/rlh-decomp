/* flashes_statics_init 0x1be468: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * The static constructor of the particle and flash arrays: counting loops over 1024, 128, 256 and 16 objects
 * (burst_particles, burst_alt_particles, particle_bursts, flash_records by their sizes; inferred) whose constructors
 * were emptied, so only the loops (each body a few R5900 padding nops) are left (inferred).
 * Its later loops are `goto` loops: the original keeps their -1 inside the loop, as a loop that loop.c never optimised does; a `for` loop's -1 is hoisted (lead, pass 2: the static-init family; why the original's later loops weren't optimised is open, likely the C++ static initialisers these were made from). */
#include "burst.h"

void flashes_statics_init(void)
{
    int i;
    int j;
    int k;
    int m;

    for (i = 1023; i != -1; i--)
        ;
    j = 127;
next_j:
    j--;
    if (j != -1)
        goto next_j;
    k = 255;
next_k:
    k--;
    if (k != -1)
        goto next_k;
    m = 15;
next_m:
    m--;
    if (m != -1)
        goto next_m;
}
