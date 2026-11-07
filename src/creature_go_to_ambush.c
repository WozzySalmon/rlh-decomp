/* creature_go_to_ambush 0x11a4b8: sends a creature to an ambush point (kind 0x38). With no point given it finds the nearest by route, links the two (route flag 0x20000000, route goal and node, move target at the point, state 0x9000000b, or that as the state to return to from states 0x8000008, 0x8000027 and 0x1800000b), and returns 0 if there is none. With a point given it places the creature oriented at the point's position with its own heading and up, picks the point's spot and poses it. Returns 1 (0 only when none was found); does nothing, returning 1, when no ambush point exists. */
#include "creature_update.h"
#include "path.h"
#include "attach.h"
#include "player.h"

int creature_go_to_ambush(Creature *creature, Actor *point)
{
    Actor *self = (Actor *)creature;
    AmbushPointData *d;
    RwV3d *p;

    if (kind_lists[0x38].first == 0)
        return 1;
    if (point == 0) {
        point = actor_find_by_route(self, 0x38, -1, 0);
        if (point == 0)
            return 0;
        d = AMBUSH_POINT_DATA(point);
        creature->route_flags |= 0x20000000;
        creature->route_goal = (RwV3d *)actor_nearest_path_node_toward(point, self);
        creature->route_node = actor_nearest_path_node_toward(self, point);
        p = point->attach ? actor_target_position(point->attach) : &point->pos;
        creature->move_target.x = p->x;
        creature->move_target.y = p->y;
        creature->move_target.z = p->z;
        if (d->node_index == -1)
            d->spot = creature->route_goal;
        else
            d->spot = (RwV3d *)path_node_by_index(d->node_index);
        p = point->attach ? actor_target_position(point->attach) : &point->pos;
        creature->move_target.x = p->x;
        creature->target = point;
        creature->move_target.y = p->y;
        creature->move_target.z = p->z;
        ACTOR_FIELD(creature, float, 0x1d0) = 0.25f;
        if (creature->state == 0x8000008 || creature->state == 0x8000027 || creature->state == 0x1800000b)
            creature->prev_state = 0x9000000b;
        else
            creature->state = 0x9000000b;
    } else {
        RwV3d pos, fwd, up;
        RwV3d *a, *b, *c;

        d = AMBUSH_POINT_DATA(point);
        a = point->attach ? actor_target_position(point->attach) : &point->pos;
        pos.x = a->x; pos.y = a->y; pos.z = a->z;
        b = self->attach ? &path_point_position(self->attach)->at : &self->forward;
        fwd.x = b->x; fwd.y = b->y; fwd.z = b->z;
        c = self->attach ? &path_point_position(self->attach)->up : &self->up;
        up.x = c->x; up.y = c->y; up.z = c->z;
        actor_place_oriented(self, &pos, &fwd, &up);
        if (d->node_index == -1)
            d->spot = (RwV3d *)actor_nearest_path_node_toward(point, self);
        else
            d->spot = (RwV3d *)path_node_by_index(d->node_index);
        creature->ambush_target = point;
        creature_ambush_pose(creature, point);
    }
    return 1;
}
