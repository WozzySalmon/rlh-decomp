/* path_point_by_index 0x1eb3d0: the address of path point `index` (0x30 bytes each, the position first). */
#include "path.h"

RwV3d *path_point_by_index(int index)
{
    return (RwV3d *)(path_points + index * 0x30);
}
