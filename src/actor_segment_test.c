/* actor_segment_test 0x1975c8: byte for byte the original's (match_check.py: MATCH, 2026-11-18, since the six
 * component reads are plain pinned loads in the original order, a dirz temp and small asm/fence nudges keep their
 * schedule, and both reply tests keep the original registers without a header change).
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

#define QFIELD(query, off) (*(int *)((char *)(query) + (off)))

int actor_segment_test(SegmentQuery *query)
{
    /* nudge: pin the query and the two actor copies to the registers the original uses */
    register SegmentQuery *q asm("$18");
    register Actor *a asm("$5");
    register Actor *b asm("$4");
    RwV3d hit, dir, closest, v, scaled;
    int reply;
    float t;

    asm("" : "=r"(q) : "0"(query)); /* nudge: keep the query in $18 */
    a = q->current;
    b = a;

    if (a == q->ignore || a->class_flags == 0)
        return 0;
    if (a->flags & 0x1000001)
        return 0;
    if ((q->mode & 2) && a->body != 0 && ((Body *)a->body)->wall_kind < 0)
        return 0;
    if (QFIELD(q, 0x30) != 0 && b->kind != QFIELD(q, 0x30))
        return 0;
    if (QFIELD(q, 0x34) != 0 && b->kind == QFIELD(q, 0x34))
        return 0;
    if (QFIELD(q, 0x38) != 0 && b->type != QFIELD(q, 0x38))
        return 0;
    if (QFIELD(q, 0x3c) != 0 && b->type == QFIELD(q, 0x3c))
        return 0;
    if (q->categories != 0 && !(b->class_flags & q->categories))
        return 0;
    if (q->excluded != 0 && (b->class_flags & q->excluded))
        return 0;

    if (b->field_110 == 1) {
        RwV3d *h;
        float t;
        float hx, hy, frac;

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
                /* nudge: the reply load after the call must land in $2 as the original's
                 * does; the header's int return keeps $2 off the allocator's shortlist */
                register int rv asm("$2");

                rv = reply;
                if (rv != 0)
                    return (int)q->current;
            }
        }
        asm volatile("" ::: "memory"); /* nudge: keep the box's return-0 block distinct */
        return 0;
    }
    if (a->kind == KIND_WATER) {
        RwV3d *h;
        float hx, hy, frac;

        asm volatile("" : : : "$4"); /* nudge: keep the actor copy next to the call */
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
        register float vx asm("$f1"); /* nudge: the attach test keeps v.x in $f1 */

        p = a->attach ? actor_target_position(a->attach) : &a->pos;
        from = &q->from;
        to = &q->to;
        arg0 = from;
        arg1 = to;
        /* nudge: keep the four call/load bases in the original's registers */
        asm("" : "=r"(arg0) : "0"(arg0));
        asm("" : "=r"(arg1) : "0"(arg1));
        asm("" : "=r"(from) : "0"(from));
        asm("" : "=r"(to) : "0"(to));
        hp = &hit;
        asm("" : "=r"(hp) : "0"(hp)); /* nudge: keep the hit base off the stack */

        hit.x = p->x;
        {
            register float py asm("$f0"), pz asm("$f1"); /* nudge: the p.y and p.z registers */

            py = p->y;
            hit.y = py;
            pz = p->z;
            hit.z = pz;
        }
        t = segment_closest_param_xz(arg0, arg1, hp);
        {
            /* nudge: the six component loads keep the original float registers */
            register float tz asm("$f9"), fz asm("$f5"), tx asm("$f7");
            register float fx asm("$f4"), ty asm("$f6"), fy asm("$f3");
            float dirz;

            tz = to->z;
            asm("" : "=f"(tz) : "0"(tz)); /* nudge: raise the first load priority */
            asm volatile("" ::: "memory"); /* nudge: hold the following loads back */
            fz = from->z;
            dirz = tz - fz;
            tx = q->to.x;
            asm("" : "=f"(tx) : "0"(tx)); /* nudge: keep this load ahead of fx */
            fx = q->from.x;
            asm("" : "=f"(fx) : "0"(fx)); /* nudge: keep this load ahead of the y pair */
            asm volatile("" ::: "memory"); /* nudge: place dir.z before to.y load */
            ty = to->y;
            asm volatile("" ::: "memory"); /* nudge: keep from.y load after to.y */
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
                    /* nudge: the in-range sums land in $f4/$f3 as in the original */
                    register float cx asm("$f4") = fx + scaled.x;
                    register float cy asm("$f3") = fy + scaled.y;
                    float cz = fz + scaled.z;

                    closest.x = cx;
                    closest.y = cy;
                    closest.z = cz;
                }
            asm volatile("" : : "f"(fx), "f"(fy), "f"(fz)); /* nudge: keep v's copy after closest */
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
        asm volatile("" ::: "memory"); /* nudge: the height test reloads v.y from the stack */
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
        asm volatile("" ::: "$3"); /* nudge: steer the reply load register */
        if (reply == 0)
            return 0;
        return (int)q->current;
    }
}
