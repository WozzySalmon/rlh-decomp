/* collision_add_wall_segment 0x1a3c88: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since
 * the two copies each get their own point and the first copy's x and z are pinned to $f0 and $f1 as the
 * original loads them).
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
        /* nudge: the original loads a->x into $f0 and a->z into $f1; without the pins the two swap */
        register float ax asm("$f0") = a->x;
        register float az asm("$f1") = a->z;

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
