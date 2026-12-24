/* collision_clip_polygon_band_alt 0x1a9cd0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since
 * it is the first clip's text with an array of two points, flattened through a pointer that walks, and the segment
 * is measured from *b).
 * Clips the closed polygon (16-byte vertices, height at +4) to low <= y
 * <= high edge by edge as collision_clip_polygon_band does, but flattens each clipped point to y = 0 and keeps only
 * the two extreme points along the first segment found: *a and *b. Returns 0 (no point), 1 (one point, in *a, or all
 * within 1e-5 squared) or 2 (a segment a-b) (verified from the disassembly). */
#include "collision.h"

static __inline__ void vector_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void vector_subtract(RwV3d *o, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void vector_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

/* 0 below the band, 1 in it, 2 above */
static __inline__ int band_side(float y, float low, float high)
{
    if (y < low)
        return 0;
    if (y > high)
        return 2;
    return 1;
}

/* The point where the edge from `from` crosses the height `plane`; the original keeps t, at and step for all of them. */
#define EDGE_CROSS(o, from, edge, plane) \
    t = (-(from)->y + (plane)) / (edge)->y; \
    step.x = t * (edge)->x; \
    step.y = t * (edge)->y; \
    step.z = t * (edge)->z; \
    vector_add(&at, &step, (from)); \
    vector_copy((o), &at)

static __inline__ void vector_all(RwV3d *o, RwV3d *v)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ float vector_dot(RwV3d *a, RwV3d *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void flatten(PaddedV3 *v, int i)
{
    v += i;
    v->v.y = 0.0f;
}

int collision_clip_polygon_band_alt(PaddedV3 *vertices, int count, float low, float high, RwV3d *a, RwV3d *b)
{
    RwV3d edge;
    PaddedV3 out[2];
    RwV3d along;
    RwV3d at;
    RwV3d step;
    PaddedV3 *from;
    PaddedV3 *to;
    float t;
    int from_side;
    int side;
    int found;
    int points;
    int i;

    {
        int k;

        for (k = 1; k != -1; k--)      /* out[2] being set up: a C++ array constructor that does nothing (inferred) */
            ;
    }
    found = 0;
    from = vertices + count - 1;
    from_side = band_side(from->v.y, low, high);
    for (i = 0; i < count; i++) {
        to = &vertices[i];
        points = 0;
        vector_subtract(&at, &to->v, &from->v);
        vector_copy(&edge, &at);
        if (to->v.y < low) {
            side = 0;
            if (from_side == 1) {
                EDGE_CROSS(&out[points++].v, &from->v, &edge, low);
            } else if (from_side == 2) {
                EDGE_CROSS(&out[points++].v, &from->v, &edge, high);
                EDGE_CROSS(&out[points++].v, &from->v, &edge, low);
            }
        } else if (to->v.y > high) {
            side = 2;
            if (from_side == 0) {
                EDGE_CROSS(&out[points++].v, &from->v, &edge, low);
                EDGE_CROSS(&out[points++].v, &from->v, &edge, high);
            } else if (from_side == 1) {
                EDGE_CROSS(&out[points++].v, &from->v, &edge, high);
            }
        } else {
            side = 1;
            if (from_side == 0) {
                EDGE_CROSS(&out[points++].v, &from->v, &edge, low);
            } else if (from_side == 2) {
                EDGE_CROSS(&out[points++].v, &from->v, &edge, high);
            }
            vector_copy(&out[points++].v, &to->v);
        }
        while (points > 0) {
            points--;
            flatten(out, points);
            if (found == 0) {
                vector_all(a, &out[points].v);
                found = 1;
            } else if (found == 1) {
                vector_all(b, &out[points].v);
                vector_subtract(&at, b, a);
                vector_copy(&along, &at);
                t = vector_dot(&along, &along);
                if (t > 1e-05f)
                    found = 2;
            } else {
                vector_subtract(&at, &out[points].v, a);
                if (vector_dot(&at, &along) < 0.0f) {
                    vector_all(a, &out[points].v);
                } else {
                    vector_subtract(&step, &out[points].v, b);
                    if (vector_dot(&step, &along) > 0.0f)
                        vector_all(b, &out[points].v);
                }
            }
        }
        from_side = side;
        from = to;
    }
    return found;
}
