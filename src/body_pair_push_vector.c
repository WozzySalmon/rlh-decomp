/* body_pair_push_vector 0x1a3f60: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since each point
 * of the floor plan is declared where it is worked out, the two centres go to the tests through pointers, and one
 * answer is returned at the end, and it is built as C++).
 * Tests two bodies for overlap by their shapes (actor field +0x110: 1 an oriented box, 2 a cylinder, else a circle
 * by the body radius) and, when they touch, gives the horizontal direction a leaves b (out_push = x, 0, z) and the
 * depth. Both heights must overlap. Cylinder against box is the circle-against-rectangle test; box against box takes
 * the best of two circle tests and the eight corners tested against the other box (separating-axis style). The
 * cylinder-box case with the box first leaves the depth negated, even when nothing hit (verified from the
 * disassembly). Returns 1 on contact, else 0. */
#define BUILT_AS_CXX
#include "collision.h"
#include "camera_actor.h"

#define SHAPE_BOX 1          /* verified */
#define SHAPE_CYLINDER 2     /* verified (the role names are inferred) */

#define SMALLER(a, b) ((a) < (b) ? (a) : (b))

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Points of the floor plan (x and z); the original keeps each in a 16-byte slot of its own. */
static __inline__ void flat_of(XzPoint *o, RwV3d *v)
{
    float x = v->x;
    float z = v->z;

    o->x = x;
    o->z = z;
}

static __inline__ void sub_vec2(XzPoint *o, XzPoint *a, XzPoint *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    o->x = x;
    o->z = z;
}

static __inline__ void add_vec2(XzPoint *o, XzPoint *a, XzPoint *b)
{
    float x = a->x + b->x;
    float z = a->z + b->z;

    o->x = x;
    o->z = z;
}

static __inline__ void scale_vec2(XzPoint *o, XzPoint *v, float k)
{
    float x = v->x * k;
    float z = v->z * k;

    o->x = x;
    o->z = z;
}

static __inline__ void times_vec2(XzPoint *o, XzPoint *v, float k)
{
    float x = k * v->x;
    float z = k * v->z;

    o->x = x;
    o->z = z;
}

static __inline__ void neg_vec2(XzPoint *o, XzPoint *v)
{
    float x = -v->x;
    float z = -v->z;

    o->x = x;
    o->z = z;
}

static __inline__ float dot_vec2(XzPoint *a, XzPoint *b)
{
    return a->x * b->x + a->z * b->z;
}

/* A push on the floor plan as a direction in space. */
static __inline__ void push_out(float *out, XzPoint *push)
{
    RwV3d v;

    v.x = push->x;
    v.y = 0.0f;
    v.z = push->z;
    copy_vec3((RwV3d *)out, &v);
}

/* Half a size, on the floor plan. */
static __inline__ void half_of(XzPoint *o, RwV3d *size)
{
    XzPoint flat __attribute__((aligned(16)));

    flat_of(&flat, size);
    scale_vec2(o, &flat, 0.5f);
}

/* A cylinder against a box: the circle-against-rectangle test, when their heights overlap. */
static __inline__ int cylinder_box_push(RwV3d *foot, float height, float radius, RwV3d *box_place, RwV3d *box_size, RwMatrix *box_frame,
                                        float *out_push, float *out_depth)
{
    PaddedVec place;
    XzPoint push __attribute__((aligned(16)));
    XzPoint circle __attribute__((aligned(16)));
    XzPoint rect __attribute__((aligned(16)));
    XzPoint axis_x __attribute__((aligned(16)));
    XzPoint axis_z __attribute__((aligned(16)));
    XzPoint half __attribute__((aligned(16)));

    copy_vec3(&place.v, box_place);
    if (foot->y + height < place.v.y)
        return 0;
    if (place.v.y + box_size->y < foot->y)
        return 0;
    flat_of(&circle, foot);
    flat_of(&rect, &place.v);
    flat_of(&axis_x, &box_frame->right);
    flat_of(&axis_z, &box_frame->at);
    half_of(&half, box_size);
    if (collision_circle_oriented_rect_push(&circle, &rect, &axis_x, &axis_z, &half, radius, &push, out_depth) == 1) {
        out_push[0] = push.x;
        out_push[1] = 0.0f;
        out_push[2] = push.z;
        return 1;
    }
    return 0;
}

/* A box's corners after the first, relative to its centre, on round (-+, --, +-). */
static __inline__ void other_corners(XzPoint *corners, XzPoint *axes, XzPoint *half)
{
    XzPoint x1 __attribute__((aligned(16)));
    XzPoint z1 __attribute__((aligned(16)));
    XzPoint x2 __attribute__((aligned(16)));
    XzPoint z2 __attribute__((aligned(16)));
    XzPoint x3 __attribute__((aligned(16)));
    XzPoint z3 __attribute__((aligned(16)));

    times_vec2(&x1, &axes[0], -half->x);
    times_vec2(&z1, &axes[1], half->z);
    add_vec2(&corners[0], &x1, &z1);
    times_vec2(&x2, &axes[0], -half->x);
    times_vec2(&z2, &axes[1], -half->z);
    add_vec2(&corners[1], &x2, &z2);
    times_vec2(&x3, &axes[0], half->x);
    times_vec2(&z3, &axes[1], -half->z);
    add_vec2(&corners[2], &x3, &z3);
}

/* A point against a box: its depth inside and the push out along the nearer axis, or 0 when it is outside. */
static __inline__ int point_box_push(XzPoint *point, XzPoint *centre, XzPoint *axes, XzPoint *half, XzPoint *push, float *depth)
{
    XzPoint apart __attribute__((aligned(16)));
    XzPoint along __attribute__((aligned(16)));
    XzPoint inside __attribute__((aligned(16)));

    sub_vec2(&apart, point, centre);
    along.x = dot_vec2(&apart, &axes[0]);
    inside.x = __builtin_fabsf(along.x);
    if (inside.x > half->x)
        return 0;
    along.z = dot_vec2(&apart, &axes[1]);
    inside.z = __builtin_fabsf(along.z);
    if (inside.z > half->z)
        return 0;
    inside.x = half->x - inside.x;
    inside.z = half->z - inside.z;
    if (inside.x > inside.z) {
        XzPoint way __attribute__((aligned(16)));
        float side = along.z >= 0.0f ? 1.0f : -1.0f;

        times_vec2(&way, &axes[1], -side);
        *push = way;
        *depth = inside.z;
    } else {
        XzPoint way __attribute__((aligned(16)));
        float side = along.x >= 0.0f ? 1.0f : -1.0f;

        times_vec2(&way, &axes[0], -side);
        *push = way;
        *depth = inside.x;
    }
    return 1;
}

/* A box against a box: the deepest of two circle tests and the eight corners tested against the other box. */
static __inline__ int box_box_push(RwV3d *place_a, RwV3d *size_a, RwMatrix *frame_a, RwV3d *place_b, RwV3d *size_b, RwMatrix *frame_b,
                                   float *out_push, float *out_depth)
{
    XzPoint best_push __attribute__((aligned(16)));
    float best;
    float reach;
    float reach_b;
    float depth;
    int i;

    if (place_a->y + size_a->y < place_b->y)
        return 0;
    if (place_b->y + size_b->y < place_a->y)
        return 0;

    /* Each point is declared where it is worked out: the original's stack slots are given out in that order. */
    XzPoint axes_a[2] __attribute__((aligned(16)));
    flat_of(&axes_a[0], &frame_a->right);
    flat_of(&axes_a[1], &frame_a->at);
    XzPoint axes_b[2] __attribute__((aligned(16)));
    flat_of(&axes_b[0], &frame_b->right);
    flat_of(&axes_b[1], &frame_b->at);
    XzPoint half_a __attribute__((aligned(16)));
    half_of(&half_a, size_a);
    XzPoint half_b __attribute__((aligned(16)));
    half_of(&half_b, size_b);
    XzPoint pos_a __attribute__((aligned(16)));
    flat_of(&pos_a, place_a);
    XzPoint *centre_a = &pos_a;
    XzPoint pos_b __attribute__((aligned(16)));
    flat_of(&pos_b, place_b);
    XzPoint corners_a[4] __attribute__((aligned(16)));
    {
        XzPoint x __attribute__((aligned(16)));
        XzPoint z __attribute__((aligned(16)));

        times_vec2(&x, &axes_a[0], half_a.x);
        times_vec2(&z, &axes_a[1], half_a.z);
        add_vec2(&corners_a[0], &x, &z);
        other_corners(&corners_a[1], axes_a, &half_a);
    }
    XzPoint corners_b[4] __attribute__((aligned(16)));
    {
        XzPoint x __attribute__((aligned(16)));
        XzPoint z __attribute__((aligned(16)));

        times_vec2(&x, &axes_b[0], half_b.x);
        times_vec2(&z, &axes_b[1], half_b.z);
        add_vec2(&corners_b[0], &x, &z);
        other_corners(&corners_b[1], axes_b, &half_b);
    }
    best = -1000.0f;
    XzPoint push __attribute__((aligned(16)));

    reach = SMALLER(half_a.x, half_a.z);
    if (collision_circle_oriented_rect_push(centre_a, &pos_b, &axes_b[0], &axes_b[1], &half_b, reach, &push, &depth)) {
        best = depth;
        best_push = push;
    }
    XzPoint *centre_b = &pos_b;
    reach_b = SMALLER(half_b.x, half_b.z);
    if (collision_circle_oriented_rect_push(centre_b, centre_a, &axes_a[0], &axes_a[1], &half_a, reach_b, &push, &depth)
        && depth > best) {
        XzPoint back __attribute__((aligned(16)));

        best = depth;
        neg_vec2(&back, &push);
        best_push = back;
    }
    for (i = 0; i < 4; i++) {
        {
            XzPoint corner __attribute__((aligned(16)));
            XzPoint unused[16] __attribute__((aligned(16))); /* never used: the original leaves these 128 bytes here (what they held is open) */

            add_vec2(&corner, &corners_a[i], &pos_a);
            if (point_box_push(&corner, &pos_b, axes_b, &half_b, &push, &depth) && depth > best) {
                best = depth;
                best_push = push;
            }
        }
        {
            XzPoint corner __attribute__((aligned(16)));

            add_vec2(&corner, &corners_b[i], &pos_b);
            if (point_box_push(&corner, &pos_a, axes_a, &half_a, &push, &depth) && depth > best) {
                XzPoint back __attribute__((aligned(16)));

                best = depth;
                neg_vec2(&back, &push);
                best_push = back;
            }
        }
    }
    if (best > 0.0f) {
        *out_depth = best;
        push_out(out_push, &best_push);
        return 1;
    }
    return 0;
}

/* Two circles, when their heights overlap. */
static __inline__ int circles_push(RwV3d *a, float height_a, float radius_a, RwV3d *b, float height_b, float radius_b,
                                   float *out_push, float *out_depth)
{
    float reach;
    float x;
    float z;
    float distance;

if (!(b->y <= a->y + height_a && a->y <= b->y + height_b))
        return 0;
    reach = radius_a + radius_b;
    x = b->x - a->x;
    if (__builtin_fabsf(x) > reach)
        return 0;
    z = b->z - a->z;
    if (__builtin_fabsf(z) > reach)
        return 0;
    distance = x * x + z * z;
    if (distance > reach * reach)
        return 0;
    if (!(distance < 1e-5f)) {
        distance = vu0_sqrt(distance);
        *out_depth = reach - distance;
        out_push[0] = x / distance;
        out_push[1] = 0.0f;
        out_push[2] = z / distance;
        return 1;
    }
    return 0;
}

int body_pair_push_vector(Body *a, Body *b, float *out_push, float *out_depth)
{
    Actor *actor_a = a->actor;
    Actor *actor_b = b->actor;
    float radius_a = body_radius(actor_a);
    float radius_b = body_radius(actor_b);
    int hit;

    if (actor_a->body_shape == SHAPE_CYLINDER && actor_b->body_shape == SHAPE_BOX) {
        hit = cylinder_box_push(&a->pos, a->step, radius_a, &b->pos, &b->size, b->frame, out_push, out_depth);
    } else if (actor_b->body_shape == SHAPE_CYLINDER && actor_a->body_shape == SHAPE_BOX) {
        hit = cylinder_box_push(&b->pos, b->step, radius_b, &a->pos, &a->size, a->frame, out_push, out_depth);
        *out_depth = -*out_depth;
    } else if (actor_a->body_shape == SHAPE_BOX && actor_b->body_shape == SHAPE_BOX) {
        hit = box_box_push(&a->pos, &a->size, a->frame, &b->pos, &b->size, b->frame, out_push, out_depth);
    } else {
        hit = circles_push(&a->pos, a->step, radius_a, &b->pos, b->step, radius_b, out_push, out_depth);
    }
    return hit;
}
