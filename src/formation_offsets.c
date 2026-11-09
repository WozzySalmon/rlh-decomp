/* formation_offsets 0x126840: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Gives formation n's squad index and spacing scale (verified); nothing for n of 32 or more. */
#include "creature.h"

void formation_offsets(int n, int *squad, float *spacing)
{
    if ((unsigned int)n < 32) {
        *squad = formation_rows[n].squad;
        *spacing = formation_rows[n].spacing;
    }
}
