/* creature_call_for_help 0x11ee28: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * kind's record is one base (ACTOR_DATA, radius stored through it), the move target is reached through a pointer
 * variable per use (one in the help-point arm, one in the common tail), the first arm has its own position
 * pointer, radius is left unset until a branch sets it, the max is a ternary, the state test is written with != so
 * the prev_state arm comes last, and the help point's attachment is read through ACTOR_FIELD so the scheduler puts
 * that load before the route_node store).
 * The creature heads for help. If a help point (kind 0x37) exists it picks the nearest by route and sets route
 * flag 0x20000000, its route goal and node and move target there, with the point's float at +0x17c as the radius;
 * either way it then makes the helper (or, with none, the blamed actor or the actor its attachment hangs on) its
 * target and move target, with radius max(its armour record's near range, 10) when no point was found, and goes to
 * CREATURE_STATE_CALL_FOR_HELP (or has that as the state to return to from
 * CREATURE_STATE_KNOCKED, CREATURE_STATE_SIDE_HIT, CREATURE_STATE_GET_UP and
 * CREATURE_STATE_STAGGER). */
#include "creature_update.h"
#include "actor_kind.h"
#include "path.h"
#include "attach.h"

void creature_call_for_help(Creature *creature, Actor *blame)
{
    Actor *self = (Actor *)creature;
    Actor *who = 0;
    RwV3d *p, *p1;
    char *d = ACTOR_DATA(self);   /* the kind's own record: its float at +0x68 (= actor +0x1d0) */
    RwV3d *mt, *mt2;
    float radius;

    if (kind_lists[KIND_REGENERATION_POINT].first) {
        who = actor_find_by_route(self, KIND_REGENERATION_POINT, -1, 0);
        if (who) {
            radius = ACTOR_FIELD(who, float, 0x17c);
            creature->route_flags |= 0x20000000;
            creature->route_goal = (RwV3d *)actor_nearest_path_node_toward(who, self);
            creature->route_node = actor_nearest_path_node_toward(self, who);
            /* the attach read goes through ACTOR_FIELD: not a struct-member access, so the scheduler moves it ahead of the route_node store (as the original's lw before sw) */
            p1 = ACTOR_FIELD(who, Actor *, 0xa4) ? actor_target_position(ACTOR_FIELD(who, Actor *, 0xa4)) : &who->pos;
            mt = &creature->move_target;
            mt->x = p1->x;
            mt->y = p1->y;
            mt->z = p1->z;
        }
    }
    if (who == 0) {
        Attach *at = (Attach *)blame->attach;
        who = blame;
        if (at && at->parent)
            who = at->parent;
        radius = (float)creature->armor->near_range;
        radius = radius < 10.0f ? 10.0f : radius;
    }
    p = who->attach ? actor_target_position(who->attach) : &who->pos;
    mt2 = &creature->move_target;
    mt2->x = p->x;
    creature->target = who;
    mt2->y = p->y;
    mt2->z = p->z;
    *(float *)(d + 0x68) = radius;
    if (creature->state != CREATURE_STATE_KNOCKED && creature->state != CREATURE_STATE_SIDE_HIT && creature->state != CREATURE_STATE_GET_UP && creature->state != CREATURE_STATE_STAGGER)
        creature->state = CREATURE_STATE_CALL_FOR_HELP;
    else
        creature->prev_state = CREATURE_STATE_CALL_FOR_HELP;
}
