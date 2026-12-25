/* collision_clip_polygon_band_alt 0x1a9cd0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since
 * it is the first clip's text with an array of two points, flattened through a pointer that walks, and the segment
 * is measured from *b).
 * Clips the closed polygon (16-byte vertices, height at +4) to low <= y
 * <= high edge by edge as collision_clip_polygon_band does, but flattens each clipped point to y = 0 and keeps only
 * the two extreme points along the first segment found: *a and *b. Returns 0 (no point), 1 (one point, in *a, or all
 * within 1e-5 squared) or 2 (a segment a-b) (verified from the disassembly). */
#include "collision.h"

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
    add_vec3(&at, &step, (from)); \
    copy_vec3((o), &at)

static __inline__ void vector_all(RwV3d *o, RwV3d *v)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;

    o->x = x;
    o->y = y;
    o->z = z;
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
        sub_vec3(&at, &to->v, &from->v);
        copy_vec3(&edge, &at);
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
            copy_vec3(&out[points++].v, &to->v);
        }
        while (points > 0) {
            points--;
            flatten(out, points);
            if (found == 0) {
                vector_all(a, &out[points].v);
                found = 1;
            } else if (found == 1) {
                vector_all(b, &out[points].v);
                sub_vec3(&at, b, a);
                copy_vec3(&along, &at);
                t = dot_vec3(&along, &along);
                if (t > 1e-05f)
                    found = 2;
            } else {
                sub_vec3(&at, &out[points].v, a);
                if (dot_vec3(&at, &along) < 0.0f) {
                    vector_all(a, &out[points].v);
                } else {
                    sub_vec3(&step, &out[points].v, b);
                    if (dot_vec3(&step, &along) > 0.0f)
                        vector_all(b, &out[points].v);
                }
            }
        }
        from_side = side;
        from = to;
    }
    return found;
}
