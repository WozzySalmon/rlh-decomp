/* path_point_by_index 0x1eb3d0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own
 * gp-relative globals declared OWN (own_fix.py)).
 * The address of path point `index` (0x30 bytes each, the position first). */
#include "path.h"
OWN(0x4109f8, char *path_points);   /* reached gp-relative in the original (own_fix.py) */

RwV3d *path_point_by_index(int index)
{
    return (RwV3d *)(path_points + index * 0x30);
}
