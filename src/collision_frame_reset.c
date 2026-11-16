/* collision_frame_reset 0x1a3c78: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Empties the per-frame wall segment arrays (verified). */
#include "collision.h"

void collision_frame_reset(void)
{
    frame_walls.count = 0;
}
