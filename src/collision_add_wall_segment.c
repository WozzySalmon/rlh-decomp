/* collision_add_wall_segment 0x1a3c88: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 39 words,
 * original 39; the point's z and x swap f0 and f1; 2026-11-20: was a forced match, its register pin dropped by the
 * owner's rule of 2026-11-19). The forced match's notes: the two copies each get their own point and the first
 * copy's z is pinned to $f1 as the original loads it.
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
        float ax = a->x;
        float az = a->z;

        p.z = az;
        p.x = ax;
        frame_walls.a[frame_walls.count] = p;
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
