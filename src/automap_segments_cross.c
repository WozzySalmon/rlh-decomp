/* automap_segments_cross 0x164908: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * 1 when the 2D segment from a0 to a1 crosses the segment from a2 to a3 (points are x then y floats, the map's x
 * and z), else 0: with e = a3 - a2, d = a1 - a0, w = a0 - a2 and the perpendiculars pe = (-e.y, e.x), pd = (-d.y,
 * d.x), the denominator e.pd and the two numerators w.pe and w.pd must each lie between 0 and the denominator
 * (verified: disassembly; the port's note).
 * The two numerators are worked out before the denominator (inferred: with `den` first, GCC gives w.pd $f8 and
 * w.pe $f5, and the two products come out swapped). */
#include "automap.h"

int automap_segments_cross(RwV2d *a0, RwV2d *a1, RwV2d *a2, RwV2d *a3)
{
    RwV2d e, d, w, pe, pd;
    float den, t1, t2;

    e.x = a3->x - a2->x;
    e.y = a3->y - a2->y;
    d.x = a1->x - a0->x;
    d.y = a1->y - a0->y;
    w.x = a0->x - a2->x;
    w.y = a0->y - a2->y;
    pe.x = -e.y;
    pe.y = e.x;
    pd.x = -d.y;
    pd.y = d.x;
    t1 = w.x * pe.x + w.y * pe.y;
    t2 = w.x * pd.x + w.y * pd.y;
    den = e.x * pd.x + e.y * pd.y;
    if (den > 0.0f) {
        if (t1 < 0.0f || den < t1)
            return 0;
    } else {
        if (0.0f < t1 || t1 < den)
            return 0;
    }
    if (den > 0.0f) {
        if (t2 < 0.0f || den < t2)
            return 0;
    } else {
        if (0.0f < t2 || t2 < den)
            return 0;
    }
    return 1;
}
