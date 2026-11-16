/* sway_find 0x19f508: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the loop breaks on
 * the match and tests i == 10 after it, so i is used past the loop and GCC keeps the index (mult by 52) instead of
 * walking a pointer).
 * The sway record of an actor in the ten-slot table, or 0: the first slot in use whose actor
 * is that one (the loop leaves i at 10 when no slot is). */
#include "sway.h"

SwayRecord *sway_find(Actor *actor)
{
    int i;

    if (!actor)
        return 0;
    for (i = 0; i < 10; i++) {
        if (sway_table[i].used == 0)
            continue;
        if (sway_table[i].actor == actor)
            break;
    }
    if (i == 10)
        return 0;
    return &sway_table[i];
}
