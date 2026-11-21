/* collision_add_wall_segment 0x1a3c88: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since a
 * count read into a local before the first copy gives that point the original's float registers and store order).
 * Each copy keeps its own point local.
 * Appends a wall segment: the x and z of a and b, the kind mask and the
 * height band low..high, to the per-frame arrays; no bounds check (verified). */
#include "collision.h"

void collision_add_wall_segment(RwV3d *a, RwV3d *b, int kind, float low, float high)
{
    XzPoint *wb;
    int n;

    /* Two blocks, each with its own point: given one point for both copies,
     * the two stores of the second copy did not come out as the original's. */
    {
        XzPoint p;
        int at = frame_walls.count;

        p.x = a->x;
        p.z = a->z;
        frame_walls.a[at] = p;
    }
    {
        XzPoint q;

        q.x = b->x;
        q.z = b->z;
        wb = frame_walls.b;
        wb[frame_walls.count] = q;
    }
    n = frame_walls.count;
    frame_walls.kind[n] = kind;
    frame_walls.low[n] = low;
    frame_walls.high[n] = high;
    frame_walls.count++;
}
