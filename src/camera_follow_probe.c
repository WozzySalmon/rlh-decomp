/* camera_follow_probe 0x110ee0: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors, and the VU0 helpers name no memory clobber, and it is built as C++).
 * How close the follow camera's eye may come to its look point: line tests from the look point to the eye moved by
 * each of the view window's four corners (widened 0.25, turned by the game camera's matrix) and by nothing, then
 * three more at the look point's height. *out is the point on the look-to-eye line, the nearest hit's distance less
 * 0.35 from the look point (no less than 0.35 unless `no_minimum`). Returns bits 0-4 for the first five tests that
 * hit. */
#define BUILT_AS_CXX
#include "camera_actor.h"
#include "camera.h"
#include "collision.h"
#include "renderware.h"
#include "maths.h"


/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

int camera_follow_probe(RwV3d *look, RwV3d *eye, RwV3d *out, RwV3d *no_minimum)
{
    RwV2d window = *(RwV2d *)&((RwCamera *)game_view)->view_window_x;
    PaddedVec corner[5];
    PaddedVec p;
    PaddedVec unused;      /* the original's frame leaves these 16 bytes */
    float nearest;
    float d;
    unsigned char bits;
    int i;
    int n;

    window.x += 0.25f;
    window.y += 0.25f;
    for (n = 4; n != -1; n--)   /* does nothing: the original's words hold this empty loop, five passes for the five
                                 * corners (verified; inferred: C++ setting up an array whose parts need nothing) */
        ;
    set_vec3(&corner[0].v, -window.x, -window.y, 0.0f);
    set_vec3(&corner[1].v, -window.x, window.y, 0.0f);
    set_vec3(&corner[2].v, window.x, -window.y, 0.0f);
    set_vec3(&corner[3].v, window.x, window.y, 0.0f);
    set_vec3(&corner[4].v, 0.0f, 0.0f, 0.0f);
    vec3_components_mul_matrix_transposed(&corner[0].v.x, &corner[0].v.y, &corner[0].v.z, (RwMatrix *)&game_camera.view[0][0]);
    vec3_components_mul_matrix_transposed(&corner[1].v.x, &corner[1].v.y, &corner[1].v.z, (RwMatrix *)&game_camera.view[0][0]);
    vec3_components_mul_matrix_transposed(&corner[2].v.x, &corner[2].v.y, &corner[2].v.z, (RwMatrix *)&game_camera.view[0][0]);
    vec3_components_mul_matrix_transposed(&corner[3].v.x, &corner[3].v.y, &corner[3].v.z, (RwMatrix *)&game_camera.view[0][0]);
    {
        RwMatrix turn;     /* unused: the original's frame leaves these 64 bytes */
    }
    nearest = 99999.0f;
    bits = 0;
    for (i = 0; i < 5; i++) {
        {
            PaddedVec sum;

            add_vec3(&sum.v, eye, &corner[i].v);
            copy_vec3(&p.v, &sum.v);
        }
        if (collision_line_test(look, &p.v, &p.v, 0))
            bits |= 1 << i;
        d = point_distance(look, &p.v);
        if (d < nearest)
            nearest = d;
    }
    /* Three more at the look point's height; each counts only when it hits (verified). */
    p.v.x = eye->x;
    p.v.z = eye->z;
    p.v.y = look->y;
    if (collision_line_test(look, &p.v, &p.v, 0)) {
        d = point_distance(look, &p.v);
        if (d < nearest)
            nearest = d;
    }
    p.v.x += corner[0].v.x;
    p.v.z += corner[0].v.z;
    if (collision_line_test(look, &p.v, &p.v, 0)) {
        d = point_distance(look, &p.v);
        if (d < nearest)
            nearest = d;
    }
    copy_vec3(&p.v, eye);
    p.v.x += corner[2].v.x;
    p.v.z += corner[2].v.z;
    p.v.y = look->y;
    if (collision_line_test(look, &p.v, &p.v, 0)) {
        d = point_distance(look, &p.v);
        if (d < nearest)
            nearest = d;
    }
    {
        PaddedVec dir;
        float least;
        float reach;

        sub_vec3(&dir.v, eye, look);
        vec3_normalize_inline(&dir.v);
        least = 0.35f;
        if (no_minimum)
            least = 0.0f;
        reach = nearest - 0.35f;
        {
            PaddedVec at;

            {
                PaddedVec step;

                scale_vec3(&step.v, &dir.v, reach < least ? least : reach);
                add_vec3(&at.v, look, &step.v);
            }
            copy_vec3(out, &at.v);
        }
    }
    return bits;
}
