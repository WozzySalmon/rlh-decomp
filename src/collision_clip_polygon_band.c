/* collision_clip_polygon_band 0x1a98d8: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it
 * writes straight to out[(*out_count)++], each crossing is a macro over whole vectors, and its t is one variable of
 * the function).
 * Sutherland-Hodgman clip of a closed polygon (16-byte vertices; height is the
 * second float) to the band low <= y <= high. Each edge, from the previous vertex to this one, adds the points where
 * it crosses the planes it passes and then this vertex when it is inside. Writes the points to `out` (x, y, z only),
 * the count to *out_count (kept up to date) and returns it (verified). */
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

int collision_clip_polygon_band(PaddedV3 *vertices, int count, PaddedV3 *out, int *out_count, float low, float high)
{
    RwV3d edge;
    RwV3d at;
    RwV3d step;
    PaddedV3 *from;
    PaddedV3 *to;
    float t;
    int from_side;
    int side;
    int i;

    from = vertices + count - 1;
    from_side = band_side(from->v.y, low, high);
    *out_count = 0;
    for (i = 0; i < count; i++) {
        to = &vertices[i];
        vector_subtract(&at, &to->v, &from->v);
        vector_copy(&edge, &at);
        if (to->v.y < low) {
            side = 0;
            if (from_side == 1) {
                EDGE_CROSS(&out[(*out_count)++].v, &from->v, &edge, low);
            } else if (from_side == 2) {
                EDGE_CROSS(&out[(*out_count)++].v, &from->v, &edge, high);
                EDGE_CROSS(&out[(*out_count)++].v, &from->v, &edge, low);
            }
        } else if (to->v.y > high) {
            side = 2;
            if (from_side == 0) {
                EDGE_CROSS(&out[(*out_count)++].v, &from->v, &edge, low);
                EDGE_CROSS(&out[(*out_count)++].v, &from->v, &edge, high);
            } else if (from_side == 1) {
                EDGE_CROSS(&out[(*out_count)++].v, &from->v, &edge, high);
            }
        } else {
            side = 1;
            if (from_side == 0) {
                EDGE_CROSS(&out[(*out_count)++].v, &from->v, &edge, low);
            } else if (from_side == 2) {
                EDGE_CROSS(&out[(*out_count)++].v, &from->v, &edge, high);
            }
            vector_copy(&out[(*out_count)++].v, &to->v);
        }
        from_side = side;
        from = to;
    }
    return *out_count;
}
