/* collision_frame_reset 0x1a3c78: empties the per-frame wall segment arrays (verified). */
#include "collision.h"

void collision_frame_reset(void)
{
    frame_walls.count = 0;
}
