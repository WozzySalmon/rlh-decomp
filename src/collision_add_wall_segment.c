/* collision_add_wall_segment 0x1a3c88: appends a wall segment: the x and z of a and b, the kind mask and the
 * height band low..high, to the per-frame arrays; no bounds check (verified). */
#include "collision.h"

void collision_add_wall_segment(RwV3d *a, RwV3d *b, int kind, float low, float high)
{
    XzPoint p;
    int n;

    p.x = a->x;
    p.z = a->z;
    frame_walls.a[frame_walls.count] = p;
    p.x = b->x;
    p.z = b->z;
    frame_walls.b[frame_walls.count] = p;
    n = frame_walls.count;
    frame_walls.kind[n] = kind;
    frame_walls.low[n] = low;
    frame_walls.high[frame_walls.count] = high;
    frame_walls.count++;
}
