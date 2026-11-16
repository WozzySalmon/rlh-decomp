/* wall_list_clear 0x1a29c8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Empties a wall list. */
#include "collision.h"

void wall_list_clear(WallList *walls)
{
    walls->count = 0;
}
