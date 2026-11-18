/* actor_query_iterate 0x196f90: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the grid
 * pointer pin keeps s2 and a plain call through &actor_grid emits addiu a0,s2,%lo, and the one-member cone-limit
 * wrapper avoids the uninitialized warning).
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

typedef struct { float f; } FloatWord; /* nudge: a one-member wrapper avoids the uninitialized warning without changing the word */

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
    register void *pg asm("$18"); /* nudge: keep the grid address in s2 across the loop */
    register RwV3d *ph asm("$7"); /* nudge: the hit stores use the a3 base */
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
        register float px asm("$f1"); /* nudge: original loads the point x into f1 in both arms */
        float py, pz;
        register float ax asm("$f0"), ay asm("$f1"), az asm("$f2"); /* nudge: the staged axis loads into f0/f1/f2 */
        register float bx asm("$f0"), by asm("$f1"); /* nudge: the axis reloads into f0/f1/f0 */
        RwV3d *cp;
        register float r0 asm("$f0"), r1 asm("$f1"), r2 asm("$f2"); /* nudge: the cone's float temporaries */
        register float r3 asm("$f3"), r4 asm("$f4"), r5 asm("$f5"), r6 asm("$f6"); /* nudge: the cone's float temporaries */
        register float *cosbase asm("$3"); /* nudge: the cosine table's base is built before the arithmetic */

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
        /* nudge: the original reloads each staged component into the axis */
        __asm__ __volatile__("" ::: "memory");
        opts = query->options & 1;
        ax = t.x;
        ay = t.y;
        az = t.z;
        axis.x = ax;
        axis.y = ay;
        axis.z = az;
        if (opts & 1)
            axis.y = 0.0f;
        /* nudge: the original reloads each axis component instead of forwarding the copy */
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
        asm("" : "=&f"(r0) : "0"(r0)); /* nudge: raise the cone load */
        asm volatile("" ::: "memory"); /* nudge: the cone load precedes the axis x load */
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
        asm volatile("" ::: "memory"); /* nudge: keep the axis y store before the pending mul */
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
        asm volatile("" : : "f"(r3)); /* nudge: keep r3 live past the sum */
        asm("" : "=&f"(r4) : "0"(r4)); /* nudge: the endpoint x sum precedes the offset stores */
        offset.z = r5;
        offset.y = r1;
        asm volatile("" ::: "memory"); /* nudge: the offset stores precede the cosine lookup */
        {
            int idx;
            idx = (int)r0 & TURN_MASK;
            cos_limit.f = cosbase[idx];
            idxv = idx;
        }
        r2 = cp->z;
        r0 = cp->y;
        r2 = r2 + r5;
        asm("" : "=f"(r0) : "0"(r0), "r"(idxv)); /* nudge: hold the endpoint y sum after the index calc */
        r0 = r0 + r1;
        endp.x = r4;
        endp.y = r0;
        endp.z = r2;
        asm volatile("" ::: "memory"); /* nudge: keep the endpoint stores before the dead copy */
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
                register float cy asm("$f5"); /* nudge: centre y loads into f5 as in the original */
                register float cz asm("$f4"); /* nudge: centre z loads into f4 as in the original */
                register float ox asm("$f3"); /* nudge: the x difference lives in f3 as in the original */
                float oy;
                float oz, oz2;
                ph = &hit;
                cx = centre->x; cy = centre->y;
                cz = centre->z;
                ox = t.x - cx;
                asm("" : "=m"(t.y) : "0"(t.y), "f"(cz));
                oy = t.y - cy;
                asm("" : "=m"(t.z) : "0"(t.z), "f"(cy));
                oz = t.z - cz;

                ph->x = ox;
                offset.y = oy;
                offset.z = oz;
                asm("" : "=m"(ph->x), "=m"(offset.y), "=m"(offset.z) : "0"(ph->x), "1"(offset.y), "2"(offset.z)); /* nudge: keep the first three stores in order */
                offset.x = ox;
                ph->y = oy;
                oz2 = offset.z; /* nudge: reload the z difference as the original does */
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
