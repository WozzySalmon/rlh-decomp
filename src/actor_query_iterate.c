/* actor_query_iterate 0x196f90: The next actor of an actor search: walks the grid cells around the query's centre
 * (radius) and returns the first actor that passes the filters (not the viewer, flags & 0x1000001 clear, kind, type,
 * class bits, the extra skip actor, world section), lies within the radius and, when the cone is under 360 degrees,
 * inside the cone around the viewer's forward axis (water, kind 0x18, by a segment test instead). Returns 0 when the
 * walk is done. */
#include "actor.h"
#include "actor_kind.h"
#include "attach.h"
#include "grid.h"
#include "path.h"
#include "system.h"
#include "water.h"

static __inline__ void vec3_scale(RwV3d *dst, float s, RwV3d *src)
{
    float x = s * src->x, y = s * src->y, z = s * src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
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

        /* nudge: duplicating copy_vec3 in both arms merges the shared tail into v0 as in the original. */
        if (viewer->attach != 0)
            copy_vec3(&t, (RwV3d *)((char *)path_point_position(viewer->attach) + 0x20));
        else
            copy_vec3(&t, &viewer->forward);
        copy_vec3(&axis, &t);
        if (query->options & 1)
            axis.y = 0.0f;
        {
            RwV3d *pt = &t;

            copy_vec3(pt, &axis);
            vu0_normalize_in_place(pt);
            copy_vec3(&axis, pt);
        }
        cos_limit.f = cos_table[(int)(query->cone * 0.5f * 2048.0f / 360.0f) & TURN_MASK];
        vec3_scale(&offset, query->radius, &axis);
        add_vec3(&t, &query->centre, &offset);
        copy_vec3(&endp, &t);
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
                copy_vec3(&t, p);
                if (options & 1)
                    t.y = query->centre.y;
                {
                    RwV3d *ph = &hit;

                    sub_vec3(&offset, &t, &query->centre);
                    copy_vec3(ph, &offset);
                    dist = vu0_length_at(ph);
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
