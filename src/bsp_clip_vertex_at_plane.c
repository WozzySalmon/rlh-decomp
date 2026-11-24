/* bsp_clip_vertex_at_plane 0x186ec0: byte for byte the original's (match_check.py: MATCH, 2026-11-23).
 * Finds where the edge from a to b crosses the plane, t = (d - n.a) / (n.(b - a)), and writes the vertex there:
 * position a + (b - a) t, normal blended the same way and renormalised, colour bytes and u v blended by t
 * (verified words; roles inferred). */
#include "bsp.h"

/* nudge: RenderWare's RwV3dSub/RwV3dScale/RwV3dAdd macro shapes (do-while(0)) keep the original's schedule. */
#define RW_V3D_SUB(o, a, b) do { \
    (o)->x = (a)->x - (b)->x; \
    (o)->y = (a)->y - (b)->y; \
    (o)->z = (a)->z - (b)->z; \
} while (0)

#define RW_V3D_SCALE(o, a, s) do { \
    (o)->x = (a)->x * (s); \
    (o)->y = (a)->y * (s); \
    (o)->z = (a)->z * (s); \
} while (0)

#define RW_V3D_ADD(o, a, b) do { \
    (o)->x = (a)->x + (b)->x; \
    (o)->y = (a)->y + (b)->y; \
    (o)->z = (a)->z + (b)->z; \
} while (0)

#define RW_V3D_DOT(a, b) \
    (((a)->x * (b)->x) + ((a)->y * (b)->y) + ((a)->z * (b)->z))

void bsp_clip_vertex_at_plane(BspVertex *out, BspVertex *a, BspVertex *b, BspPlane *plane)
{
    RwV3d delta;
    float t;

    RW_V3D_SUB(&delta, &b->position, &a->position);
    t = (plane->d - RW_V3D_DOT(&plane->normal, &a->position)) / RW_V3D_DOT(&plane->normal, &delta);
    RW_V3D_SUB(&out->position, &b->position, &a->position);
    RW_V3D_SCALE(&out->position, &out->position, t);
    RW_V3D_ADD(&out->position, &out->position, &a->position);
    RW_V3D_SUB(&out->normal, &b->normal, &a->normal);
    RW_V3D_SCALE(&out->normal, &out->normal, t);
    RW_V3D_ADD(&out->normal, &out->normal, &a->normal);
    RwV3dNormalize(&out->normal, &out->normal);
    out->colour[0] = (float)(b->colour[0] - a->colour[0]) * t + (float)a->colour[0];
    out->colour[1] = (float)(b->colour[1] - a->colour[1]) * t + (float)a->colour[1];
    out->colour[2] = (float)(b->colour[2] - a->colour[2]) * t + (float)a->colour[2];
    out->colour[3] = (float)(b->colour[3] - a->colour[3]) * t + (float)a->colour[3];
    out->u = (b->u - a->u) * t + a->u;
    out->v = (b->v - a->v) * t + a->v;
}
