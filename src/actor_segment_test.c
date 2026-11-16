/* actor_segment_test 0x1975c8: whether the query's current actor meets its
 * segment (from -> to), after the filters (not the ignored actor, has class
 * bits, flags & 0x1000001 clear, the body's +0x154 not negative in mode
 * bit 1, kind, type and category tests). A box actor (+0x110 == 1) is
 * tested by the segment's entry into its box; water (kind 0x18) by
 * water_segment_test; anything else by the closest point of the segment to
 * its position within its height and radius. On a hit it records the
 * fraction and hit point and asks the actor (message 0x84) unless mode bit
 * 3 is set; returns the actor, else 0. */
#include "creature.h"
#include "actor_kind.h"
#include "attach.h"
#include "body.h"
#include "collision.h"
#include "gameplay.h"
#include "path.h"
#include "water.h"

#define QFIELD(q, off) (*(int *)((char *)(q) + (off)))

int actor_segment_test(SegmentQuery *query)
{
    Actor *a = query->current;
    RwV3d hit, pt, closest, dir;
    int reply = 0;
    float t;

    if (a == query->ignore || a->class_flags == 0)
        return 0;
    if (a->flags & 0x1000001)
        return 0;
    if ((query->mode & 2) && a->body != 0 && ((Body *)a->body)->wall_kind < 0)
        return 0;
    if (QFIELD(query, 0x30) != 0 && a->kind != QFIELD(query, 0x30))
        return 0;
    if (QFIELD(query, 0x34) != 0 && a->kind == QFIELD(query, 0x34))
        return 0;
    if (QFIELD(query, 0x38) != 0 && a->type != QFIELD(query, 0x38))
        return 0;
    if (QFIELD(query, 0x3c) != 0 && a->type == QFIELD(query, 0x3c))
        return 0;
    if (query->categories != 0 && !(a->class_flags & query->categories))
        return 0;
    if (query->excluded != 0 && (a->class_flags & query->excluded))
        return 0;

    if (a->field_110 == 1) {
        if (a->type == 0x66 && query->field_60 != 0)
            return 0;
        t = collision_segment_box_entry(query->current, &query->from, &query->to, &hit);
        if (0.0f < t) {
            query->fraction = t;
            query->hit.x = hit.x;
            query->hit.y = hit.y;
            query->hit.z = hit.z;
            if (query->mode & 8)
                return (int)query->current;
            actor_send_message(query->current, query->ignore, MSG_NOT_FLAG, (int)&reply, 0);
            if (reply != 0)
                return (int)query->current;
        }
        return 0;
    }
    if (a->kind == KIND_WATER) {
        if (!water_segment_test(a, &query->from, &query->to, &hit))
            return 0;
        query->fraction = segment_closest_param_xz(&query->from, &query->to, &hit);
        query->hit.x = hit.x;
        query->hit.y = hit.y;
        query->hit.z = hit.z;
        return (int)query->current;
    } else {
        RwV3d *p = a->attach ? actor_target_position(a->attach) : &a->pos;
        RwV3d *bp;
        float lo, hi, r;

        pt.x = p->x;
        pt.y = p->y;
        pt.z = p->z;
        t = segment_closest_param_xz(&query->from, &query->to, &pt);
        dir.x = query->to.x - query->from.x;
        dir.y = query->to.y - query->from.y;
        dir.z = query->to.z - query->from.z;
        if (t < 0.0f) {
            closest.x = query->from.x;
            closest.y = query->from.y;
            closest.z = query->from.z;
        } else if (1.0f < t) {
            closest.x = query->to.x;
            closest.y = query->to.y;
            closest.z = query->to.z;
        } else {
            closest.x = query->from.x + t * dir.x;
            closest.y = query->from.y + t * dir.y;
            closest.z = query->from.z + t * dir.z;
        }
        a = query->current;
        if (a->attach == 0)
            bp = &a->up;
        else
            bp = (RwV3d *)((char *)path_point_position(a->attach) + 0x10);
        a = query->current;
        if (0.0f < bp->y) {
            lo = pt.y;
            hi = pt.y + a->height;
            if (a->model == 0x10) {
                hi = hi + a->field_124;
                lo = pt.y + a->field_124;
            }
        } else {
            hi = pt.y;
            lo = pt.y - a->height;
        }
        if (closest.y < lo)
            return 0;
        if (hi < closest.y)
            return 0;
        dir.x = closest.x - pt.x;
        dir.y = closest.y - pt.y;
        dir.z = closest.z - pt.z;
        if (a->body == 0)
            r = a->bounding_radius;
        else
            r = ((Body *)a->body)->radius;
        if (r * r < dir.x * dir.x + dir.z * dir.z)
            return 0;
        query->fraction = t;
        query->hit.x = closest.x;
        query->hit.y = closest.y;
        query->hit.z = closest.z;
        actor_send_message(query->current, query->ignore, MSG_NOT_FLAG, (int)&reply, 0);
        if (reply == 0)
            return 0;
        return (int)query->current;
    }
}
