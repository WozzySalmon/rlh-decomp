/* collision_segment_in_circle 0x1aa2e8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the
 * original's vectors are XzPoint locals (the struct copies and the reused slots): d, e reused for the segment, q
 * for t times it).
 * Whether the x/z segment a-b touches the circle (centre c, radius r): either end inside, or the circle's centre
 * within r of the segment's infinite line (the closest point is not clamped to the ends; a segment shorter than
 * 1e-5 squared gives 0 unless an end was inside; verified). */
#include "collision.h"

/* The original writes its vectors as XzPoint locals: the two 8-byte struct
 * copies (ldl/ldr + sdl/sdr) are d = e, and the frame reuses e's slot for
 * the segment and d's for the result (verified: the original's slots). */
int collision_segment_in_circle(XzPoint *a, XzPoint *b, XzPoint *c, float radius)
{
    XzPoint d, e, q;
    float r2 = radius * radius;
    float len2, t;

    d.x = a->x - c->x;
    d.z = a->z - c->z;
    if (d.x * d.x + d.z * d.z <= r2)
        return 1;
    e.x = b->x - c->x;
    e.z = b->z - c->z;
    d = e;                     /* d is now the centre-to-b vector */
    if (d.x * d.x + d.z * d.z <= r2)
        return 1;
    e.x = b->x - a->x;         /* e is now the segment's vector */
    e.z = b->z - a->z;
    len2 = e.x * e.x + e.z * e.z;
    if (len2 < 1e-5f)
        return 0;
    t = (d.x * e.x + d.z * e.z) / len2;   /* where c's foot falls, unclamped */
    q.x = t * e.x;
    q.z = t * e.z;
    d.x = d.x - q.x;
    d.z = d.z - q.z;
    if (d.x * d.x + d.z * d.z <= r2)
        return 1;
    return 0;
}
