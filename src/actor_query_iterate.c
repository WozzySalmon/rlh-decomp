/* actor_query_iterate 0x196f90: byte for byte the original's (match_check.py: MATCH).
 * The next actor of an actor search: walks the grid cells around the query's centre (radius) and returns the first
 * actor that passes the filters (not the viewer, flags & 0x1000001 clear, kind, type, class bits, the extra skip
 * actor, world section), lies within the radius and, when the cone is under 360 degrees, inside the cone around
 * the viewer's forward axis (water, kind 0x18, by a segment test instead). Returns 0 when the walk is done. */
#include "actor.h"
#include "actor_kind.h"
#include "attach.h"
#include "grid.h"
#include "path.h"
#include "system.h"
#include "water.h"

typedef struct { float f; } FloatWord; /* a one-member wrapper: cc1 gives no uninitialized warning for it */

/* nudge: inline vector helpers keep the component load/store order and stack reloads. */
static __inline__ void vec3_copy(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void vec3_sub(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void vec3_scale(RwV3d *dst, float s, RwV3d *src)
{
    float x = s * src->x, y = s * src->y, z = s * src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void vec3_add(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x, y = a->y + b->y, z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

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

        /* nudge: duplicating vec3_copy in both arms merges the shared tail into v0 as in the original. */
        if (viewer->attach != 0)
            vec3_copy(&t, (RwV3d *)((char *)path_point_position(viewer->attach) + 0x20));
        else
            vec3_copy(&t, &viewer->forward);
        vec3_copy(&axis, &t);
        if (query->options & 1)
            axis.y = 0.0f;
        {
            RwV3d *pt = &t;

            vec3_copy(pt, &axis);
            normalize_vu0(pt);
            vec3_copy(&axis, pt);
        }
        cos_limit.f = cos_table[(int)(query->cone * 0.5f * 2048.0f / 360.0f) & TURN_MASK];
        vec3_scale(&offset, query->radius, &axis);
        vec3_add(&t, &query->centre, &offset);
        vec3_copy(&endp, &t);
    }
    a = query->current;
    if (a != 0) {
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
                vec3_copy(&t, p);
                if (options & 1)
                    t.y = query->centre.y;
                {
                    RwV3d *ph = &hit;

                    vec3_sub(&offset, &t, &query->centre);
                    vec3_copy(ph, &offset);
                    dist = vu0_length(ph);
                }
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
                    break;
            }
            a = next;
        }
    }
    return 0;
}
