/* creature_call_for_help 0x11ee28: the creature heads for help. If a help point (kind 0x37) exists it picks the nearest by route and sets route flag 0x20000000, its route goal and node and move target there, with the point's float at +0x17c as the radius; either way it then makes the helper (or, with none, the blamed actor or the actor its attachment hangs on) its target and move target, with radius max(its armour record's near range, 10) when no point was found, and goes to state 0x80000004 (or has that as the state to return to from states 0x8000008, 0x8000027, 0x1800000b and 0x8000026). */
#include "creature_update.h"
#include "path.h"
#include "attach.h"

void creature_call_for_help(Creature *creature, Actor *blame)
{
    Actor *self = (Actor *)creature;
    Actor *who = 0;
    RwV3d *p;
    float radius = 0.0f;

    if (kind_lists[0x37].first) {
        who = actor_find_by_route(self, 0x37, -1, 0);
        if (who) {
            radius = ACTOR_FIELD(who, float, 0x17c);
            creature->route_flags |= 0x20000000;
            creature->route_goal = (RwV3d *)actor_nearest_path_node_toward(who, self);
            creature->route_node = actor_nearest_path_node_toward(self, who);
            p = who->attach ? actor_target_position(who->attach) : &who->pos;
            creature->move_target.x = p->x;
            creature->move_target.y = p->y;
            creature->move_target.z = p->z;
        }
    }
    if (who == 0) {
        who = blame;
        if (blame->attach && ((Attach *)blame->attach)->parent)
            who = ((Attach *)blame->attach)->parent;
        radius = (float)creature->armor->field_14;
        if (radius < 10.0f)
            radius = 10.0f;
    }
    p = who->attach ? actor_target_position(who->attach) : &who->pos;
    creature->move_target.x = p->x;
    creature->target = who;
    creature->move_target.y = p->y;
    creature->move_target.z = p->z;
    ACTOR_FIELD(creature, float, 0x1d0) = radius;
    if (creature->state == 0x8000008 || creature->state == 0x8000027 || creature->state == 0x1800000b || creature->state == 0x8000026)
        creature->prev_state = 0x80000004;
    else
        creature->state = 0x80000004;
}
