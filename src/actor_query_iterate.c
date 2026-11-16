/* actor_query_iterate 0x196f90: the next actor of an actor search: walks the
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

/* unit vector on VU0 (vrsqrt), as the original does inline (verified) */
static void unit_vector(RwV3d *v)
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
        "sqc2 $vf5, %0\n\t"
        : "+m"(t));
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

/* length on VU0 (vmul, vaddy, vaddz, vsqrt) (verified) */
static float vu0_length(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));
    float r;

    t[0] = v->x; t[1] = v->y; t[2] = v->z; t[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf5, %1\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $8, $vi22\n\t"
        "mtc1 $8, %0"
        : "=f"(r), "+m"(t) : : "$8");
    return r;
}

Actor *actor_query_iterate(ActorQuery *query)
{
    int use_cone = 0;
    RwV3d axis, endp, hit, diff, pos, offset;
    float cos_limit = 0.0f;
    Actor *a;
    float dist;

    if (query->current == 0) {
        a = actor_grid_query_box(query->radius, &actor_grid, &query->centre, query->grid_state);
        query->current = a;
    } else {
        a = query->current->grid_next;
        query->current = a;
        if (a == 0) {
            a = actor_grid_next(&actor_grid, query->grid_state);
            query->current = a;
        }
    }
    if (dpcmp(fptodp(query->cone), 1e-6) > 0 && query->cone < 360.0f)
        use_cone = 1;
    if (use_cone) {
        Actor *viewer = query->viewer;
        RwV3d *p;

        if (viewer->attach == 0)
            p = &viewer->forward;
        else
            p = (RwV3d *)((char *)path_point_position(viewer->attach) + 0x20);
        axis.x = p->x;
        axis.y = p->y;
        axis.z = p->z;
        if (query->options & 1)
            axis.y = 0.0f;
        unit_vector(&axis);
        offset.x = query->radius * axis.x;
        offset.y = query->radius * axis.y;
        offset.z = query->radius * axis.z;
        endp.x = query->centre.x + offset.x;
        endp.y = query->centre.y + offset.y;
        endp.z = query->centre.z + offset.z;
        cos_limit = cos_table[(int)(query->cone * 0.5f * 2048.0f / 360.0f) & TURN_MASK];
    }
    a = query->current;
    if (a == 0)
        return 0;
    for (;;) {
        if (a != query->viewer && !(a->flags & 0x1000001)
            && (query->kind == 0 || a->kind == query->kind)
            && (query->kind_excluded == 0 || a->kind != query->kind_excluded)
            && (query->type == 0 || a->type == query->type)
            && (query->type_excluded == 0 || a->type != query->type_excluded)
            && (query->class_any == 0 || (a->class_flags & query->class_any))
            && (query->class_none == 0 || !(a->class_flags & query->class_none))
            && query->skip != a
            && (!(query->options & 4) || ACTOR_WORLD_SECTION(a) != -1)) {
            RwV3d *p = a->attach ? actor_target_position(a->attach) : &a->pos;

            pos = *p;
            if (query->options & 1)
                pos.y = query->centre.y;
            diff.x = pos.x - query->centre.x;
            diff.y = pos.y - query->centre.y;
            diff.z = pos.z - query->centre.z;
            dist = vu0_length(&diff);
            if (!(query->radius < dist)) {
                if (!use_cone || query->viewer == 0)
                    return a;
                if (a->kind == KIND_WATER) {
                    if (water_segment_test(a, &query->centre, &endp, &hit))
                        return a;
                } else {
                    diff.x = diff.x / dist;
                    diff.y = diff.y / dist;
                    diff.z = diff.z / dist;
                    if (!(diff.x * axis.x + diff.y * axis.y + diff.z * axis.z < cos_limit))
                        return a;
                }
            }
        }
        a = a->grid_next;
        query->current = a;
        if (a == 0) {
            a = actor_grid_next(&actor_grid, query->grid_state);
            query->current = a;
            if (a == 0)
                return 0;
        }
    }
}
