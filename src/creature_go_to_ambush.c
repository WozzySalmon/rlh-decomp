/* creature_go_to_ambush 0x11a4b8: UNCHECKED (match_check.py: NO MATCH, 60 words differ, ours 180 words, original
 * 183; the facing read keeps x in $f8 where the original has $f1 (the pattern of actor_aim_at_target, here further
 * off since the value lives longer), and the stores the barrier held move (3 words shorter); 2026-11-20: was a
 * forced match, its register pin and empty asm dropped by the owner's rule of 2026-11-19). The forced match's
 * notes: the ambush point list test is one outer `if` with the body nested and a single `return 1` after it, the
 * "no point found" return 0 is its own block placed between the spot code and the group after it, the forward and
 * up vectors' x is read in each arm of the attach test, the move target is built once through `mt` with the second
 * x store before the target store, and the copy handed to actor_place_oriented follows a memory barrier; the $f1
 * pin for the forward and up x is needed for the match too.
 * Sends a creature to an ambush point (kind 0x38). With no point given it finds the nearest by route, links the
 * two (route flag 0x20000000, route goal and node, move target at the point,
 * CREATURE_STATE_AMBUSH_RUN, or that as the state to return to from
 * CREATURE_STATE_KNOCKED, CREATURE_STATE_SIDE_HIT and CREATURE_STATE_GET_UP), and returns 0 if there is none. With a
 * point given it places the creature oriented at the point's position with its own heading and up, picks the
 * point's spot and poses it. Returns 1 (0 only when none was found); does nothing, returning 1, when no ambush
 * point exists. */
#include "creature_update.h"
#include "actor_kind.h"
#include "path.h"
#include "attach.h"
#include "player.h"

int creature_go_to_ambush(Creature *creature, Actor *point)
{
    Actor *self = (Actor *)creature;
    char *data = ACTOR_DATA(self);   /* the kind's own record: its float at +0x68 (= actor +0x1d0) and the ambush target at +0xec (= +0x254) */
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
                p = ACTOR_FIELD(point, Actor *, 0xa4) ? actor_target_position(ACTOR_FIELD(point, Actor *, 0xa4)) : &point->pos;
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
            p = ACTOR_FIELD(point, Actor *, 0xa4) ? actor_target_position(ACTOR_FIELD(point, Actor *, 0xa4)) : &point->pos;
            creature->move_target.x = p->x;
            creature->target = point;
            mt->y = p->y;
            mt->z = p->z;
            *(float *)(data + 0x68) = 0.25f;
            if (creature->state != CREATURE_STATE_KNOCKED && creature->state != CREATURE_STATE_SIDE_HIT && creature->state != CREATURE_STATE_GET_UP)
                creature->state = CREATURE_STATE_AMBUSH_RUN;
            else
                creature->prev_state = CREATURE_STATE_AMBUSH_RUN;
        } else {
            RwV3d pos, fwd, up;
            RwV3d argpos, argfwd, argup;
            AmbushPointData *d;
            RwV3d *a, *b, *c;
            /* needed for the match: each arm's x load lands in $f1 (6 words differ without it) */
            float fx;

            d = AMBUSH_POINT_DATA(point);
            a = point->attach ? actor_target_position(point->attach) : &point->pos;
            pos.x = a->x;
            pos.y = a->y;
            pos.z = a->z;
            /* the forward's x is read in each arm of the attach test, as creature_ambush_pose does */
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
            /* the up vector's x likewise, into the same $f1 */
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
            /* needed for the match: the fills must be in memory before the copies are made (54 words differ
               without it) */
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
