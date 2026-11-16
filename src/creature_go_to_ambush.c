/* creature_go_to_ambush 0x11a4b8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * ambush point list test is one outer `if` with the body nested and a single `return 1` after it, the "no point
 * found" return 0 is a label (reached by `goto`) placed between the spot code and the group after it, the forward
 * and up vectors' x is read in each arm of the attach test, the move target is built once through `mt` with the
 * second x store before the target store, and the copy handed to actor_place_oriented follows a memory barrier;
 * two compiler nudges: the "goto second" that keeps the return-0 block where the original has it, and a $f1 pin
 * for the forward and up x).
 * Sends a creature to an ambush point (kind 0x38). With no point given it finds the nearest by route, links the
 * two (route flag 0x20000000, route goal and node, move target at the point, state 0x9000000b, or that as the
 * state to return to from states 0x8000008, 0x8000027 and 0x1800000b), and returns 0 if there is none. With a
 * point given it places the creature oriented at the point's position with its own heading and up, picks the
 * point's spot and poses it. Returns 1 (0 only when none was found); does nothing, returning 1, when no ambush
 * point exists. */
#include "creature_update.h"
#include "path.h"
#include "attach.h"
#include "player.h"

int creature_go_to_ambush(Creature *creature, Actor *point)
{
    Actor *self = (Actor *)creature;
    char *data = ACTOR_DATA(self);   /* the kind's own record: its float at +0x68 (= actor +0x1d0) and the ambush target at +0xec (= +0x254) */
    RwV3d *p;
    RwV3d *mt;

    if (kind_lists[0x38].first != 0) {
        if (point == 0) {
            AmbushPointData *d;

            point = actor_find_by_route((Actor *)creature, 0x38, -1, 0);
            if (point == 0)
                goto none;
            d = AMBUSH_POINT_DATA(point);
            creature->route_flags |= 0x20000000;
            creature->route_goal = (RwV3d *)actor_nearest_path_node_toward(point, self);
            creature->route_node = actor_nearest_path_node_toward(self, point);
            /* the attach reads go through ACTOR_FIELD: not a struct-member access, so the scheduler moves the load
               ahead of the route_node store (as the original's lw before sw) */
            p = ACTOR_FIELD(point, Actor *, 0xa4) ? actor_target_position(ACTOR_FIELD(point, Actor *, 0xa4)) : &point->pos;
            mt = &creature->move_target;
            creature->move_target.x = p->x;
            mt->y = p->y;
            mt->z = p->z;
            if (d->node_index != -1)
                d->spot = (RwV3d *)path_node_by_index(d->node_index);
            else
                d->spot = creature->route_goal;
            /* nudge: the original's return-0 block is its own block laid out between the spot code and the group
               below; the jump over it keeps that order */
            goto second;
        none:
            return 0;
        second:
            p = ACTOR_FIELD(point, Actor *, 0xa4) ? actor_target_position(ACTOR_FIELD(point, Actor *, 0xa4)) : &point->pos;
            creature->move_target.x = p->x;
            creature->target = point;
            mt->y = p->y;
            mt->z = p->z;
            *(float *)(data + 0x68) = 0.25f;
            if (creature->state != 0x8000008 && creature->state != 0x8000027 && creature->state != 0x1800000b)
                creature->state = 0x9000000b;
            else
                creature->prev_state = 0x9000000b;
        } else {
            RwV3d pos, fwd, up;
            RwV3d argpos, argfwd, argup;
            AmbushPointData *d;
            RwV3d *a, *b, *c;
            register float fx asm("$f1");   /* nudge: the original loads the forward's and the up vector's x into $f1 in each arm */

            d = AMBUSH_POINT_DATA(point);
            a = point->attach ? actor_target_position(point->attach) : &point->pos;
            pos.x = a->x;
            pos.y = a->y;
            pos.z = a->z;
            /* nudge: the original loads the forward's x in each arm of the attach test (creature_ambush_pose's shape) */
            if (self->attach) {
                b = &path_point_position(self->attach)->at;
                fx = b->x;
            } else {
                fx = self->forward.x;
                b = &self->forward;
            }
            fwd.x = fx;
            fwd.y = b->y;
            fwd.z = b->z;
            /* nudge: the up vector's x is read in each arm too, into the same $f1 */
            if (self->attach) {
                c = &path_point_position(self->attach)->up;
                fx = c->x;
            } else {
                fx = self->up.x;
                c = &self->up;
            }
            up.x = fx;
            up.y = c->y;
            up.z = c->z;
            /* nudge: the fills must be in memory before the copies are made, as the original's */
            asm volatile("" ::: "memory");
            /* the original hands actor_place_oriented its own copy of each vector, written out here */
            argpos.x = pos.x;
            argpos.y = pos.y;
            argpos.z = pos.z;
            argfwd.x = fwd.x;
            argfwd.y = fwd.y;
            argfwd.z = fwd.z;
            argup.x = up.x;
            argup.y = up.y;
            argup.z = up.z;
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
