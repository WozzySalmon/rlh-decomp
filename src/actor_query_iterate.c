/* actor_query_iterate 0x196f90: UNCHECKED (match_check.py: NO MATCH, 292 words differ, ours 294 words, original
 * 298; without the pins the grid address leaves s2 and the hit stores use another base than a3, which moves the
 * saved registers from the first word (4 words shorter); 2026-11-20: was a forced match, its 14 register pins and
 * ten empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: the grid pointer pin keeps
 * s2 and a plain call through &actor_grid emits addiu a0,s2,%lo, and the one-member cone-limit wrapper avoids the
 * uninitialized warning.
 * The next actor of an actor search: walks the
 * grid cells around the query's centre (radius) and returns the first actor
 * that passes the filters (not the viewer, flags & 0x1000001 clear, kind,
 * type, class bits, the extra skip actor, world section), lies within the
 * radius and, when the cone is under 360 degrees, inside the cone around
 * the viewer's forward axis (water, kind 0x18, by a segment test instead).
 * Returns 0 when the walk is done. */
#include "actor.h"
#include "actor_kind.h"
#include "attach.h"
#include "grid.h"
#include "path.h"
#include "system.h"
#include "water.h"

typedef struct { float f; } FloatWord; /* a one-member wrapper: cc1 gives no uninitialized warning for it */

/* Unit vector on VU0, in place in the caller's 16-byte aligned slot (verified: no jal in the original). */
static __inline__ void normalize_vu0(RwV3d *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(v) : "memory");
}

/* Length on VU0 of a 16-byte aligned vector, read where it is (verified). */
static __inline__ float vu0_length(RwV3d *v)
{
    float r;
    int t;

    __asm__ __volatile__(
        "lqc2 $vf5, 0(%2)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "=r"(t) : "r"(v) : "memory");
    return r;
}

Actor *actor_query_iterate(ActorQuery *query)
{
    int use_cone;
    RwV3d axis, endp, t, offset, hit;
    Actor *a;
    Actor *first, *next;
    void *pg;
    RwV3d *ph;
    int idxv;
    unsigned int options; /* the query flags, reloaded after the attach call as in the original */
    float dist;
    FloatWord cos_limit;

    if (query->current == 0) {
        first = actor_grid_query_box(query->radius, &actor_grid, &query->centre, query->grid_state);
        query->current = first;
    } else {
        first = query->current->grid_next;
        query->current = first;
        if (first == 0) {
            first = actor_grid_next(&actor_grid, query->grid_state);
            query->current = first;
        }
    }
    use_cone = 0;
    if (dpcmp(fptodp(query->cone), 1e-6) > 0 && query->cone < 360.0f)
        use_cone = 1;
    if (use_cone) {
        Actor *viewer = query->viewer;
        RwV3d *p;
        int opts;
        float px;
        float py, pz;
        float ax;
        float ay, az;
        float bx;
        float by;
        RwV3d *cp;
        float r0;
        float r1, r2;
        float r3, r4;
        float r5;
        float r6;
        float *cosbase;

        if (viewer->attach != 0) {
            p = (RwV3d *)((char *)path_point_position(viewer->attach) + 0x20);
            px = p->x;
        } else {
            p = &viewer->forward;
            px = p->x;
        }
        t.x = px;
        py = p->y;
        t.y = py;
        pz = p->z;
        t.z = pz;
        opts = query->options & 1;
        ax = t.x;
        ay = t.y;
        az = t.z;
        axis.x = ax;
        axis.y = ay;
        axis.z = az;
        if (opts & 1)
            axis.y = 0.0f;
        bx = axis.x;
        by = axis.y;
        {
            RwV3d *pt;
            pt = &t;
            pt->x = bx;
            pt->y = by;
            bx = axis.z;
            pt->z = bx;
            normalize_vu0(pt);
        }
        cp = &query->centre;
        r0 = query->cone;
        r3 = t.x;
        cosbase = cos_table;
        axis.x = r3;
        r1 = 0.5f;
        r0 = r0 * r1;
        r2 = 2048.0f;
        p = &t;
        r6 = p->y;
        r5 = 360.0f;
        r0 = r0 * r2;
        axis.y = r6;
        r1 = query->radius;
        r2 = p->z;
        r0 = r0 / r5;
        r3 = r1 * r3;
        r4 = query->centre.x;
        r5 = r1 * r2;
        axis.z = r2;
        r1 = r1 * r6;
        offset.x = r3;
        r4 = r4 + r3;
        offset.z = r5;
        offset.y = r1;
        {
            int idx;
            idx = (int)r0 & TURN_MASK;
            cos_limit.f = cosbase[idx];
            idxv = idx;
        }
        r2 = cp->z;
        r0 = cp->y;
        r2 = r2 + r5;
        r0 = r0 + r1;
        endp.x = r4;
        endp.y = r0;
        endp.z = r2;
        t.x = r4;
        t.y = r0;
        t.z = r2;
    }
    a = query->current;
    if (a == 0)
        goto done;
    pg = &actor_grid;
    goto test;
    do { } while (0);
latch:
    a = next;
test:
    for (;;) {
        if (a != query->viewer && !(a->flags & 0x1000001)
            && (query->kind == 0 || a->kind == query->kind)
            && (query->kind_excluded == 0 || a->kind != query->kind_excluded)
            && (query->type == 0 || a->type == query->type)
            && (query->type_excluded == 0 || a->type != query->type_excluded)
            && (query->class_any == 0 || (a->class_flags & query->class_any))
            && (query->class_none == 0 || !(a->class_flags & query->class_none))
            && query->skip != a
            && (!((options = query->options) & 4) || ACTOR_WORLD_SECTION(a) != -1)) {
            RwV3d *p;

            if (a->attach != 0) {
                p = actor_target_position(a->attach);
                a = query->current;
                options = query->options;
            } else {
                p = &a->pos;
            }
            t.x = p->x;
            t.y = p->y;
            t.z = p->z;
            if (options & 1)
                t.y = query->centre.y;
            {
                RwV3d *centre = &query->centre;
                float cx;
                float cy;
                float cz;
                float ox;
                float oy;
                float oz, oz2;
                ph = &hit;
                cx = centre->x; cy = centre->y;
                cz = centre->z;
                ox = t.x - cx;
                oy = t.y - cy;
                oz = t.z - cz;

                ph->x = ox;
                offset.y = oy;
                offset.z = oz;
                offset.x = ox;
                ph->y = oy;
                oz2 = offset.z; /* the original reloads the z difference here */
                ph->z = oz2;
            }
            dist = vu0_length(ph);
            if (!(query->radius < dist)) {
                if (!use_cone || query->viewer == 0)
                    return a;
                if (a->kind == KIND_WATER) {
                    int wet = water_segment_test(a, &query->centre, &endp, &hit);
                    a = query->current;
                    if (wet == 0)
                        goto next_actor;
                } else {
                    offset.x = offset.x / dist;
                    offset.y = offset.y / dist;
                    offset.z = offset.z / dist;
                    if (offset.x * axis.x + offset.y * axis.y + offset.z * axis.z < cos_limit.f)
                        goto next_actor;
                }
                return a;
            }
        }
next_actor:
        next = a->grid_next;
        query->current = next;
        if (next == 0) {
            next = actor_grid_next(&actor_grid, query->grid_state);
            query->current = next;
            if (next == 0)
                goto done;
        }
        goto latch;
    }
done:
    return 0;
}
