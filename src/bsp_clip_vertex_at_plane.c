/* bsp_clip_vertex_at_plane 0x186ec0: UNCHECKED (match_check.py: NO MATCH, 84 words differ, ours 164 words,
 * original 164; without them the registers and the order of the loads and stores differ from +0x4 on (not looked
 * into further: a large difference, left for the matching pass); 2026-11-20: was a forced match, its seven
 * register pins and eleven empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: keeps
 * the needed float head values in the original's registers, splits the dot products and the scaled-vector blocks
 * with empty asm barriers, and names the x/y products so the store order is the original's.
 * Finds where the edge from a to b crosses the plane, t = (d - n.a) / (n.(b - a)), and writes the vertex there: position a + (b - a) t, normal blended the same way and renormalised, colour bytes and u v blended by t (verified words; roles inferred). */
#include "bsp.h"

void bsp_clip_vertex_at_plane(BspVertex *out, BspVertex *a, BspVertex *b, BspPlane *plane)
{
    RwV3d delta;
    float t, na, nd;
    /* Empty asms split the original's scheduling regions: dot products, the divide and the two
     * scaled-vector blocks. */
    float ax;
    float ay;
    float az;
    float bx;
    float by;
    float bz;
    float nx;
    float ny;
    float nz;
    float nax, ndx, nay, naz, ndy, ndz, d, px, py, qx, qy;

    bx = b->position.x; ax = a->position.x;
    by = b->position.y; ay = a->position.y;
    delta.x = bx - ax;
    bz = b->position.z; az = a->position.z;
    delta.y = by - ay;
    delta.z = bz - az;
    nx = plane->normal.x; ny = plane->normal.y;
    nax = nx * ax;
    nz = plane->normal.z;
    ndx = nx * delta.x;
    d = plane->d;
    nay = ny * ay;
    naz = nz * az;
    ndy = ny * delta.y;
    ndz = nz * delta.z;
    na = nax + nay + naz;
    nd = ndx + ndy + ndz;
    t = (d - na) / nd;
    out->position.x = b->position.x - a->position.x;
    out->position.y = b->position.y - a->position.y;
    out->position.z = b->position.z - a->position.z;
    px = out->position.x * t; py = out->position.y * t;
    out->position.x = px;
    out->position.y = py;
    out->position.z = out->position.z * t;
    out->position.x = out->position.x + a->position.x;
    out->position.y = out->position.y + a->position.y;
    out->position.z = out->position.z + a->position.z;
    out->normal.x = b->normal.x - a->normal.x;
    out->normal.y = b->normal.y - a->normal.y;
    out->normal.z = b->normal.z - a->normal.z;
    qx = out->normal.x * t; qy = out->normal.y * t;
    out->normal.x = qx;
    out->normal.y = qy;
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
