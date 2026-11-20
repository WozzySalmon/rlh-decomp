/* actor_segment_test 0x1975c8: UNCHECKED (match_check.py: NO MATCH, 255 words differ, ours 285 words, original
 * 292; without the pin and the opaque query copy the query leaves s2, the other actor leaves a0, and the reply is
 * loaded into another register after the call (7 words shorter); 2026-11-20: was a forced match, its 13 register
 * pins and 14 empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: the six component
 * reads are plain pinned loads in the original order, a dirz temp and small asm/fence nudges keep their schedule,
 * and both reply tests keep the original registers without a header change.
 * Whether the query's current actor meets its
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

int actor_segment_test(SegmentQuery *query)
{
    /* The four filter words are SegmentQuery.kind_type_tests; the byte-pointer form keeps their
     * original base and instruction order. */
#define Q_FIELD(name) (*(int *)((char *)q + (int)&((SegmentQuery *)0)->name))
    SegmentQuery *q;
    Actor *a;
    Actor *b;
    RwV3d hit, dir, closest, v, scaled;
    int reply;
    float t;

    q = query;
    a = q->current;
    b = a;

    if (a == q->ignore || a->class_flags == 0)
        return 0;
    if (a->flags & 0x1000001)
        return 0;
    if ((q->mode & 2) && a->body != 0 && ((Body *)a->body)->wall_kind < 0)
        return 0;
    if (Q_FIELD(kind_type_tests[0]) != 0 && b->kind != Q_FIELD(kind_type_tests[0]))
        return 0;
    if (Q_FIELD(kind_type_tests[4]) != 0 && b->kind == Q_FIELD(kind_type_tests[4]))
        return 0;
    if (Q_FIELD(kind_type_tests[8]) != 0 && b->type != Q_FIELD(kind_type_tests[8]))
        return 0;
    if (Q_FIELD(kind_type_tests[12]) != 0 && b->type == Q_FIELD(kind_type_tests[12]))
        return 0;
    if (q->categories != 0 && !(b->class_flags & q->categories))
        return 0;
    if (q->excluded != 0 && (b->class_flags & q->excluded))
        return 0;

    if (b->field_110 == 1) {
        RwV3d *h;
        float t;
        float hx, hy;

        if (a->type == 0x66 && q->field_60 != 0)
            return 0;
        t = collision_segment_box_entry(q->current, &q->from, &q->to, &hit);
        if (0.0f < t) {
            hx = hit.x;
            hy = hit.y;
            h = &q->hit;
            q->fraction = t;
            h->x = hx;
            h->y = hy;
            h->z = hit.z;
            if (q->mode & 8)
                return (int)q->current;
            actor_send_message(q->current, q->ignore, MSG_NOT_FLAG, (int)&reply, 0);
            {
                /* the original loads the reply into $2 after the call */
                int rv;

                rv = reply;
                if (rv != 0)
                    return (int)q->current;
            }
        }
        return 0;
    }
    if (a->kind == KIND_WATER) {
        RwV3d *h;
        float hx, hy, frac;

        if (!water_segment_test(a, &q->from, &q->to, &hit))
            return 0;
        frac = segment_closest_param_xz(&q->from, &q->to, &hit);
        hx = hit.x;
        hy = hit.y;
        q->fraction = frac;
        h = &q->hit;
        h->x = hx;
        h->y = hy;
        h->z = hit.z;
        return (int)q->current;
    } else {
        int reply;
        RwV3d *p, *bp, *h, *from, *to, *arg0, *arg1, *hp;
        float lo, hi, r, d2;
        float vx;

        p = a->attach ? actor_target_position(a->attach) : &a->pos;
        from = &q->from;
        to = &q->to;
        arg0 = from;
        arg1 = to;
        hp = &hit;

        hit.x = p->x;
        {
            float py, pz;

            py = p->y;
            hit.y = py;
            pz = p->z;
            hit.z = pz;
        }
        t = segment_closest_param_xz(arg0, arg1, hp);
        {
            float tz, fz, tx;
            float fx, ty, fy;
            float dirz;

            tz = to->z;
            fz = from->z;
            dirz = tz - fz;
            tx = q->to.x;
            fx = q->from.x;
            ty = to->y;
            fy = from->y;
            dir.z = dirz;
            dir.y = ty - fy;
            dir.x = tx - fx;

            if (t < 0.0f) {
                closest.x = fx;
                closest.y = fy;
                closest.z = fz;
            } else if (1.0f < t) {
                closest.x = tx;
                closest.y = ty;
                closest.z = tz;
            } else {
                scaled.x = t * dir.x;
                scaled.y = t * dir.y;
                scaled.z = t * dir.z;
                {
                    float cx = fx + scaled.x;
                    float cy = fy + scaled.y;
                    float cz = fz + scaled.z;

                    closest.x = cx;
                    closest.y = cy;
                    closest.z = cz;
                }
            v.x = closest.x;
            v.y = closest.y;
            v.z = closest.z;
            }
        }
        a = q->current;
        if (a->attach != 0) {
            RwV3d *pp = path_point_position(a->attach);
            a = q->current;
            bp = (RwV3d *)((char *)pp + 0x10);
            vx = bp->x;
        } else {
            vx = a->up.x;
            bp = &a->up;
        }
        v.x = vx;
        v.y = bp->y;
        v.z = bp->z;
        {
            if (0.0f < v.y) {
            lo = hit.y;
            hi = hit.y + a->height;
            if (a->model == 0x10) {
                lo = hit.y + a->field_124;
                hi = hi + a->field_124;
            }
            } else {
                hi = hit.y;
                lo = hit.y - a->height;
            }
        }
        if (closest.y < lo)
            return 0;
        if (hi < closest.y)
            return 0;
        {
            float dx = closest.x - hit.x;
            float dy = closest.y - hit.y;
            float dz = closest.z - hit.z;
            float d2v = dx * dx + dz * dz;

            d2 = d2v;
            v.y = dy;
            dir.x = dx;
            dir.y = dy;
            dir.z = dz;
            v.x = dx;
            v.z = dz;
        }
        if (a->body != 0)
            r = ((Body *)a->body)->radius;
        else
            r = a->bounding_radius;
        if (r * r < d2)
            return 0;
        {
            float cx = closest.x, cy = closest.y;

            q->fraction = t;
            h = &q->hit;
            h->x = cx;
            h->y = cy;
            h->z = closest.z;
        }
        actor_send_message(q->current, q->ignore, MSG_NOT_FLAG, (int)&reply, 0);
        if (reply == 0)
            return 0;
        return (int)q->current;
    }
}

#undef Q_FIELD
