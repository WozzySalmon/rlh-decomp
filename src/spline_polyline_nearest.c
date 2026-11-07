/* spline_polyline_nearest 0x1d8688: the parameter of the point nearest the target along the spline's control points taken as a polyline (looped if the spline loops); the start (0) if none is nearer. (verified) */
#include "spline.h"

float spline_polyline_nearest(SplineWalker *w)
{
    char *pts = (char *)w->spline->points;   /* points are 0x20 bytes each, position first (verified) */
#define PT(i) ((RwV3d *)(pts + (i) * 0x20))
    RwV3d prev, a, b, seg;
    float best, bestp = 0.0f;
    int i;

    prev.x = (*PT(0)).x;
    prev.y = (*PT(0)).y;
    prev.z = (*PT(0)).z;
    a.x = w->target.x - (*PT(0)).x;
    a.y = w->target.y - (*PT(0)).y;
    a.z = w->target.z - (*PT(0)).z;
    best = (a.x * a.x + a.y * a.y) + a.z * a.z;
    for (i = 1; i <= w->segments; i++) {
        RwV3d *cur = PT(i % w->spline->count);
        float dot, d2;

        seg.x = cur->x - prev.x;
        seg.y = cur->y - prev.y;
        seg.z = cur->z - prev.z;
        b.x = w->target.x - cur->x;
        b.y = w->target.y - cur->y;
        b.z = w->target.z - cur->z;
        dot = (a.x * seg.x + a.y * seg.y) + a.z * seg.z;
        d2 = (b.x * b.x + b.y * b.y) + b.z * b.z;
        if (0.0f <= dot && (b.x * seg.x + b.y * seg.y) + b.z * seg.z <= 0.0f) {
            float s = dot / ((seg.x * seg.x + seg.y * seg.y) + seg.z * seg.z);
            RwV3d r;

            r.x = a.x - s * seg.x;
            r.y = a.y - s * seg.y;
            r.z = a.z - s * seg.z;
            d2 = (r.x * r.x + r.y * r.y) + r.z * r.z;
            if (d2 < best) {
                bestp = (float)(i - 1) + s;
                best = d2;
            }
        } else if (d2 < best) {
            bestp = (float)i;
            best = d2;
        }
        prev.x = cur->x;
        prev.y = cur->y;
        prev.z = cur->z;
        a = b;
    }
    return bestp;
}
#undef PT
