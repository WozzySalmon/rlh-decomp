/* collision_segment_box_entry 0x1a81e8: where the segment from..to first meets the sides of the actor's
 * box, as a share of the segment (0 for none), the point written to *hit. The box (body size +0x70..0x78,
 * centred in x and z, base at the body position) is built as four vertical faces in box_corners, turned
 * by the actor's matrix; each face's plane is crossed by the segment either way and the crossing must lie
 * within the face's span on all three axes with 0.05 slack. Top and bottom are never tested (verified). */
#include "collision.h"
#include "light.h"
#include "joint_pose.h"
#include "renderware.h"

#define SLACK 0.05f

/* Normalise on VU0 with vrsqrt then a multiply, as the original does (verified). */
static __inline__ void vu0_normalize_rsqrt(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v->x; t[1] = v->y; t[2] = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0"
        : "=m"(*(Vec4f *)t) : "0"(*(Vec4f *)t));
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

/* p within [min(a, b) - SLACK, max(a, b) + SLACK] (verified). */
static int in_span(float p, float a, float b)
{
    float lo = a < b ? a : b;
    float hi = b < a ? a : b;

    if (!(lo - SLACK <= p))
        return 0;
    if (!(p <= hi + SLACK))
        return 0;
    return 1;
}

/* Whether the segment crosses face f's plane (by either normal) inside the face; the share into *t.
 * xa..zb index box_corners' floats: the two corners whose coordinates bound each axis (verified). */
static int face_hit(int f, RwV3d *from, RwV3d *delta, float *t_out, int xa, int xb, int ya, int yb, int za, int zb)
{
    float *v = &box_corners[0].x;
    RwV3d point;
    float t;

    if (!segment_plane_intersect(from, delta, &box_corners[4 * f], &box_face_normals[f], &point, &t)
        && !segment_plane_intersect(from, delta, &box_corners[4 * f], &box_face_normals_neg[f], &point, &t))
        return 0;
    if (!in_span(point.x, v[xa], v[xb]))
        return 0;
    if (!in_span(point.y, v[ya], v[yb]))
        return 0;
    if (!in_span(point.z, v[za], v[zb]))
        return 0;
    *t_out = t;
    return 1;
}

float collision_segment_box_entry(Actor *box, RwV3d *from, RwV3d *to, RwV3d *hit)
{
    Body *body = box->body;
    RwMatrix m;
    RwV3d start, delta;
    float sx = body->size.x, sy = body->size.y, sz = body->size.z;
    float hx = sx * 0.5f, nhx = -sx * 0.5f, hz = sz * 0.5f, nhz = -sz * 0.5f;
    float t[4], best;
    int found[4];
    int i;

    /* The four faces' corners: +z (0..3), -z (4..7), +x (8..11), -x (12..15). */
    box_corners[0].x = nhx; box_corners[0].y = sy; box_corners[0].z = hz;
    box_corners[1].x = hx;  box_corners[1].y = sy; box_corners[1].z = hz;
    box_corners[2].x = hx;  box_corners[2].y = 0.0f; box_corners[2].z = hz;
    box_corners[3].x = nhx; box_corners[3].y = 0.0f; box_corners[3].z = hz;
    box_corners[4].x = hx;  box_corners[4].y = sy; box_corners[4].z = nhz;
    box_corners[5].x = nhx; box_corners[5].y = sy; box_corners[5].z = nhz;
    box_corners[6].x = nhx; box_corners[6].y = 0.0f; box_corners[6].z = nhz;
    box_corners[7].x = hx;  box_corners[7].y = 0.0f; box_corners[7].z = nhz;
    box_corners[8].x = hx;  box_corners[8].y = sy; box_corners[8].z = hz;
    box_corners[9].x = hx;  box_corners[9].y = sy; box_corners[9].z = nhz;
    box_corners[10].x = hx; box_corners[10].y = 0.0f; box_corners[10].z = nhz;
    box_corners[11].x = hx; box_corners[11].y = 0.0f; box_corners[11].z = hz;
    box_corners[12].x = nhx; box_corners[12].y = sy; box_corners[12].z = nhz;
    box_corners[13].x = nhx; box_corners[13].y = sy; box_corners[13].z = hz;
    box_corners[14].x = nhx; box_corners[14].y = 0.0f; box_corners[14].z = hz;
    box_corners[15].x = nhx; box_corners[15].y = 0.0f; box_corners[15].z = nhz;
    box_face_normals[0].x = 0.0f;  box_face_normals[0].y = 0.0f; box_face_normals[0].z = 1.0f;
    box_face_normals[1].x = 0.0f;  box_face_normals[1].y = 0.0f; box_face_normals[1].z = -1.0f;
    box_face_normals[2].x = -1.0f; box_face_normals[2].y = 0.0f; box_face_normals[2].z = 0.0f;
    box_face_normals[3].x = 1.0f;  box_face_normals[3].y = 0.0f; box_face_normals[3].z = 0.0f;

    /* Turn the normals by the actor's matrix alone, then the corners by it and the body position. */
    frame_set_matrix((RwMatrix *)&box->right, &m);
    m.pos.x = 0.0f; m.pos.y = 0.0f; m.pos.z = 0.0f;
    RwMatrixUpdate(&m);
    RwV3dTransformPoints(box_face_normals, box_face_normals, 4, &m);
    for (i = 0; i < 4; i++)
        vu0_normalize_rsqrt(&box_face_normals[i]);
    for (i = 0; i < 4; i++) {
        box_face_normals_neg[i].x = -box_face_normals[i].x;
        box_face_normals_neg[i].y = -box_face_normals[i].y;
        box_face_normals_neg[i].z = -box_face_normals[i].z;
    }
    body_update_bounds(body);
    m.pos.x = body->pos.x; m.pos.y = body->pos.y; m.pos.z = body->pos.z;
    RwMatrixUpdate(&m);
    RwV3dTransformPoints(box_corners, box_corners, 16, &m);

    if (ACTOR_FIELD(box, int, 0x170) & 8) {
        float *src = &box_corners[0].x, *dst = &box_corners_saved[0].x;

        box_segment_from = *from;
        box_segment_to = *to;
        for (i = 0; i < 48; i++)
            dst[i] = src[i];
    }

    for (i = 0; i < 4; i++)
        found[i] = 0;
    start = *from;
    delta.x = to->x - from->x;
    delta.y = to->y - from->y;
    delta.z = to->z - from->z;

    found[0] = face_hit(0, &start, &delta, &t[0], 0, 3, 1, 10, 2, 5);
    found[1] = face_hit(1, &start, &delta, &t[1], 12, 15, 13, 22, 14, 17);
    found[2] = face_hit(2, &start, &delta, &t[2], 24, 27, 25, 34, 26, 29);
    found[3] = face_hit(3, &start, &delta, &t[3], 36, 39, 37, 46, 38, 41);

    if (!found[0] && !found[1] && !found[2] && !found[3])
        return 0.0f;
    best = 999999.0f;   /* the original's 0x497423f0 (verified: lui at 0x1a92d8) */
    for (i = 0; i < 4; i++) {
        if (found[i] && t[i] < best)
            best = t[i];
    }
    hit->x = start.x + delta.x * best;
    hit->y = start.y + delta.y * best;
    hit->z = start.z + delta.z * best;
    return best;
}
