/* wall_list_clear 0x1a29c8: empties a wall list. */
#include "collision.h"

void wall_list_clear(WallList *walls)
{
    walls->count = 0;
}
