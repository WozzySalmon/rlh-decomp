/* actor_segment_test 0x1975c8: byte for byte the original's (match_check.py: MATCH).
 * Whether the query's current actor meets its segment (from -> to), after the filters (not the ignored actor,
 * has class bits, flags & 0x1000001 clear, the body's +0x154 not negative in mode bit 1, kind, type and
 * category tests). A box actor (+0x110 == 1) is tested by the segment's entry into its box; water (kind 0x18)
 * by water_segment_test; anything else by the closest point of the segment to its position within its height
 * and radius. On a hit it records the fraction and hit point and asks the actor (message 0x84) unless mode
 * bit 3 is set; returns the actor, else 0. */
#include "creature.h"
#include "actor_kind.h"
#include "attach.h"
#include "body.h"
#include "collision.h"
#include "gameplay.h"
#include "path.h"
#include "water.h"

/* nudge: inline vector helpers with out-pointers keep the component load/store order and stack reloads. */
static __inline__ void vec3_copy(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void vec3_sub(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ void vec3_scale(RwV3d *dst, float s, RwV3d *src)
{
    dst->x = s * src->x;
    dst->y = s * src->y;
    dst->z = s * src->z;
}

static __inline__ void vec3_add(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

int actor_segment_test(SegmentQuery *query)
{
    /* The four filter words are SegmentQuery.kind_type_tests; the byte-pointer form keeps their
     * original base and instruction order. */
#define Q_FIELD(name) (*(int *)((char *)query + (int)&((SegmentQuery *)0)->name))
    Actor *a, *b;
    RwV3d hit, dir, closest, v, scaled;
    int reply;
    float t;

    a = query->current;
    if (a == query->ignore || a->class_flags == 0)
        return 0;
    if (a->flags & 0x1000001)
        return 0;
    if ((query->mode & 2) && a->body != 0 && ((Body *)a->body)->wall_kind < 0)
        return 0;
    /* nudge: reloading query->current into b keeps the filter checks in a0 while a stays in a1. */
    b = query->current;
    if (Q_FIELD(kind_type_tests[0]) != 0 && b->kind != Q_FIELD(kind_type_tests[0]))
        return 0;
    if (Q_FIELD(kind_type_tests[4]) != 0 && b->kind == Q_FIELD(kind_type_tests[4]))
        return 0;
    if (Q_FIELD(kind_type_tests[8]) != 0 && b->type != Q_FIELD(kind_type_tests[8]))
        return 0;
    if (Q_FIELD(kind_type_tests[12]) != 0 && b->type == Q_FIELD(kind_type_tests[12]))
        return 0;
    if (query->categories != 0 && !(b->class_flags & query->categories))
        return 0;
    if (query->excluded != 0 && (b->class_flags & query->excluded))
        return 0;

    if (b->body_shape == 1) {
        float t;

        if (a->type == 0x66 && query->skip_type_102 != 0)
            return 0;
        t = collision_segment_box_entry(query->current, &query->from, &query->to, &hit);
        if (0.0f < t) {
            query->fraction = t;
            vec3_copy(&query->hit, &hit);
            if (query->mode & 8)
                return (int)query->current;
            actor_send_message(query->current, query->ignore, MSG_NOT_FLAG, (int)&reply, 0);
            if (reply == 0)
                return 0;
            return (int)query->current;
        }
        return 0;
    }
    if (a->kind == KIND_WATER) {
        if (!water_segment_test(a, &query->from, &query->to, &hit))
            return 0;
        query->fraction = segment_closest_param_xz(&query->from, &query->to, &hit);
        vec3_copy(&query->hit, &hit);
        return (int)query->current;
    } else {
        int reply2;
        float lo, hi, r, d2;

        {
            RwV3d *p;

            if (a->attach != 0)
                p = actor_target_position(a->attach);
            else
                p = &a->pos;
            vec3_copy(&hit, p);
        }
        t = segment_closest_param_xz(&query->from, &query->to, &hit);
        vec3_sub(&dir, &query->to, &query->from);
        if (t < 0.0f) {
            vec3_copy(&closest, &query->from);
        } else if (1.0f < t) {
            vec3_copy(&closest, &query->to);
        } else {
            vec3_scale(&scaled, t, &dir);
            vec3_add(&v, &query->from, &scaled);
            vec3_copy(&closest, &v);
        }
        a = query->current;
        /* nudge: duplicating vec3_copy in both arms lets GCC merge the shared tail and keep the v.y reload. */
        if (a->attach != 0) {
            RwV3d *pp = path_point_position(a->attach);
            a = query->current;
            vec3_copy(&v, (RwV3d *)((char *)pp + 0x10));
        } else {
            vec3_copy(&v, &a->up);
        }
        if (0.0f < v.y) {
            lo = hit.y;
            hi = hit.y + a->height;
            if (a->model == 0x10) {
                lo = hit.y + a->box_centre_y;
                hi = hi + a->box_centre_y;
            }
        } else {
            hi = hit.y;
            lo = hit.y - a->height;
        }
        if (closest.y < lo)
            return 0;
        if (hi < closest.y)
            return 0;
        vec3_sub(&v, &closest, &hit);
        vec3_copy(&dir, &v);
        d2 = v.x * v.x + v.z * v.z;
        if (a->body != 0)
            r = ((Body *)a->body)->radius;
        else
            r = a->bounding_radius;
        if (r * r < d2)
            return 0;
        query->fraction = t;
        vec3_copy(&query->hit, &closest);
        actor_send_message(query->current, query->ignore, MSG_NOT_FLAG, (int)&reply2, 0);
        if (reply2 == 0)
            return 0;
        return (int)query->current;
    }
}

#undef Q_FIELD
