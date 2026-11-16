/* wall_list_add 0x1a29d0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Appends the segment a-b to a wall list (no bound check). */
#include "collision.h"

void wall_list_add(WallList *walls, XzPoint *a, XzPoint *b)
{
    *(XzPoint *)&walls->seg[walls->count].ax = *a;
    *(XzPoint *)&walls->seg[walls->count].bx = *b;
    walls->count++;
}
