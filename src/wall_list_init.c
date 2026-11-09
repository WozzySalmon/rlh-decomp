/* wall_list_init 0x1a2998: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 *
 * Empties a wall list: an empty loop `for (i = 199; i != -1; i--)` (the original's 200-entry clear with nothing left in the body, which the compiler pads with nops: verified, same words) and the count (+0xc80) set to 0; returns walls (verified: the words). */
#include "collision.h"

WallList *wall_list_init(WallList *walls)
{
    int i;

    for (i = 199; i != -1; i--)
        ;
    walls->count = 0;
    return walls;
}
