/* creature_go_to_ambush 0x11a4b8: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * Sends a creature to an ambush point (kind 0x38). With no point given it finds the nearest by route, links the
 * two (route flag 0x20000000, route goal and node, move target at the point, CREATURE_STATE_AMBUSH_RUN, or that as
 * the state to return to from CREATURE_STATE_KNOCKED, CREATURE_STATE_SIDE_HIT and CREATURE_STATE_GET_UP), and
 * returns 0 if there is none. With a point given it places the creature oriented at the point's position with its
 * own heading and up, picks the point's spot and poses it. Returns 1 (0 only when none was found); does nothing,
 * returning 1, when no ambush point exists. */
#include "creature_update.h"
#include "actor_kind.h"
#include "path.h"
#include "attach.h"
#include "player.h"

static __inline__ void v3_copy(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int creature_go_to_ambush(Creature *creature, Actor *point)
{
    Actor *self = (Actor *)creature;
    /* the kind's own record: float at +0x68 (= actor +0x1d0) and ambush target at +0xec (= +0x254) */
    char *data = ACTOR_DATA(self);
    RwV3d *p;
    RwV3d *mt;

    if (kind_lists[KIND_BOSS_AMBUSH].first != 0) {
        if (point == 0) {
            AmbushPointData *d;

            point = actor_find_by_route((Actor *)creature, KIND_BOSS_AMBUSH, -1, 0);
            if (point != 0) {
                d = AMBUSH_POINT_DATA(point);
                creature->route_flags |= 0x20000000;
                creature->route_goal = (RwV3d *)actor_nearest_path_node_toward(point, self);
                creature->route_node = actor_nearest_path_node_toward(self, point);
                /* the attach reads go through ACTOR_FIELD: not a struct-member access, so the scheduler moves the
                   load ahead of the route_node store (as the original's lw before sw) */
                p = ACTOR_FIELD(point, Actor *, 0xa4)
                    ? actor_target_position(ACTOR_FIELD(point, Actor *, 0xa4)) : &point->pos;
                mt = &creature->move_target;
                creature->move_target.x = p->x;
                mt->y = p->y;
                mt->z = p->z;
                if (d->node_index != -1)
                    d->spot = (RwV3d *)path_node_by_index(d->node_index);
                else
                    d->spot = creature->route_goal;
            } else {
                /* no point on this route: nothing to do */
                return 0;
            }
            p = ACTOR_FIELD(point, Actor *, 0xa4)
                ? actor_target_position(ACTOR_FIELD(point, Actor *, 0xa4)) : &point->pos;
            creature->move_target.x = p->x;
            creature->target = point;
            mt->y = p->y;
            mt->z = p->z;
            *(float *)(data + 0x68) = 0.25f;
            if (creature->state != CREATURE_STATE_KNOCKED
                && creature->state != CREATURE_STATE_SIDE_HIT
                && creature->state != CREATURE_STATE_GET_UP)
                creature->state = CREATURE_STATE_AMBUSH_RUN;
            else
                creature->prev_state = CREATURE_STATE_AMBUSH_RUN;
        } else {
            RwV3d pos, fwd, up;
            RwV3d argpos, argfwd, argup;
            AmbushPointData *d;
            RwV3d *a;

            d = AMBUSH_POINT_DATA(point);
            a = point->attach ? actor_target_position(point->attach) : &point->pos;
            v3_copy(&pos, a);
            if (self->attach)
                v3_copy(&fwd, &path_point_position(self->attach)->at);
            else
                v3_copy(&fwd, &self->forward);
            if (self->attach)
                v3_copy(&up, &path_point_position(self->attach)->up);
            else
                v3_copy(&up, &self->up);
            v3_copy(&argpos, &pos);
            v3_copy(&argfwd, &fwd);
            v3_copy(&argup, &up);
            actor_place_oriented(self, &argpos, &argfwd, &argup);
            if (d->node_index != -1)
                d->spot = (RwV3d *)path_node_by_index(d->node_index);
            else
                d->spot = (RwV3d *)actor_nearest_path_node_toward(point, self);
            *(Actor **)(data + 0xec) = point;
            creature_ambush_pose(creature, point);
        }
    }
    return 1;
}
