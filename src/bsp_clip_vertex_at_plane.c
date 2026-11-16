/* bsp_clip_vertex_at_plane 0x186ec0: UNCHECKED (match_check.py: NO MATCH, 86 words differ, ours 164 words,
 * original 164; same instructions, but our schedule starts with the plane loads where the original starts with the
 * b - a subtraction and stores the first out position after the division).
 * Finds where the edge from a to b crosses the plane, t = (d - n.a) / (n.(b - a)), and writes the vertex there: position a + (b - a) t, normal blended the same way and renormalised, colour bytes and u v blended by t (verified words; roles inferred). */
#include "bsp.h"

void bsp_clip_vertex_at_plane(BspVertex *out, BspVertex *a, BspVertex *b, BspPlane *plane)
{
    RwV3d delta;
    float t, na, nd;

    delta.x = b->position.x - a->position.x;
    delta.y = b->position.y - a->position.y;
    delta.z = b->position.z - a->position.z;
    na = plane->normal.x * a->position.x + plane->normal.y * a->position.y + plane->normal.z * a->position.z;
    nd = plane->normal.x * delta.x + plane->normal.y * delta.y + plane->normal.z * delta.z;
    t = (plane->d - na) / nd;
    out->position.x = b->position.x - a->position.x;
    out->position.y = b->position.y - a->position.y;
    out->position.z = b->position.z - a->position.z;
    out->position.x = out->position.x * t;
    out->position.y = out->position.y * t;
    out->position.z = out->position.z * t;
    out->position.x = out->position.x + a->position.x;
    out->position.y = out->position.y + a->position.y;
    out->position.z = out->position.z + a->position.z;
    out->normal.x = b->normal.x - a->normal.x;
    out->normal.y = b->normal.y - a->normal.y;
    out->normal.z = b->normal.z - a->normal.z;
    out->normal.x = out->normal.x * t;
    out->normal.y = out->normal.y * t;
    out->normal.z = out->normal.z * t;
    out->normal.x = out->normal.x + a->normal.x;
    out->normal.y = out->normal.y + a->normal.y;
    out->normal.z = out->normal.z + a->normal.z;
    RwV3dNormalize(&out->normal, &out->normal);
    out->colour[0] = (float)(b->colour[0] - a->colour[0]) * t + (float)a->colour[0];
    out->colour[1] = (float)(b->colour[1] - a->colour[1]) * t + (float)a->colour[1];
    out->colour[2] = (float)(b->colour[2] - a->colour[2]) * t + (float)a->colour[2];
    out->colour[3] = (float)(b->colour[3] - a->colour[3]) * t + (float)a->colour[3];
    out->u = (b->u - a->u) * t + a->u;
    out->v = (b->v - a->v) * t + a->v;
}
