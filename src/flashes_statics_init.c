/* flashes_statics_init 0x1be468: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * The static constructor of the particle and flash arrays (inferred). It is four countdowns over 1024, 128, 256
 * and 16 objects (burst_particles, burst_alt_particles, particle_bursts and flash_records, by their sizes;
 * inferred), and nothing else: each loop's body is nops (verified in the words), which an empty body gets too.
 * The last three countdowns are `goto` loops, and that is needed for the match: the original loads each loop's -1
 * inside the loop, and as a `for`, `while` or `do` loop GCC hoists it above the loop instead (a `while` loop comes
 * out 6 words longer, 41 against the original's 35). Why the original's last three loops escape that optimisation
 * is open; likely the C++ static initialisers they came from. The first countdown is a `for` loop because the
 * original does hoist its -1 (`li v1,-1` before the loop, verified in the words).
 */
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
