/* actor_find_target 0x196048: picks a target for `self` among the actors of
 * the classes in `cls` (an actor search around it, range = the larger of its
 * armour's near range and twice the sight range, at most `range`; 12 when
 * flag 8). `prefer` (may be 0) is kept while it can still be targeted (and,
 * without flag 1, is inside the view cone). `flag` bits: 1 prefer another
 * actor than `prefer` for the in-cone pick, 2 ignore the "behind" result of
 * the cone test, 8 short range; the rest go to actor_can_target.
 * The result is the farther-but-seen in-cone pick when flag 1 finds one,
 * else the nearest in-cone actor, else the nearest seen outside the cone,
 * else `prefer` (0 when it is already in CREATURE_STATE_DEAD_FADE).
 * Declared with an Actor * first argument (player.h and the creature files
 * declare it with their own record types).
 * Written from the disassembly; the roles are inferred. */
#include "actor.h"
#include "actor_kind.h"
#include "actor_update.h"
#include "cone.h"
#include "gameplay.h"
#include "maths.h"
#include "creature.h"   /* CREATURE_STATE_DEAD_FADE */

static Actor *find_target(Actor *self, int cls, Actor *prefer, int flag, float angle, float range, float f27_in)
{
    ActorQuery query;
    float dist, reply;
    int behind;
    float best_far_dist = 1e16f;     /* f24: nearest seen actor outside the cone */
    float best_cone_dist = 1e16f;    /* f25: nearest in-cone actor (flag 1 pick) */
    float best_alt_dist = 1e16f;     /* f26: nearest in-cone actor */
    Actor *best_far = 0, *best_cone = 0, *best_alt = 0;
    float reach, prefer_dist;
    ActorArmor *armor;
    Actor *cand;

    prefer_dist = f27_in;

    if (flag & 8) {
        reach = 12.0f;
    } else {
        armor = (ActorArmor *)ACTOR_ARMOR(self);
        reach = (float)armor->field_14;
        if (reach < (float)(armor->field_1c << 1))
            reach = (float)armor->field_1c * 2.0f;
    }
    if (range < reach)
        reach = range;

    if (prefer != 0) {
        int can = actor_can_target(reach, self, prefer, &dist, flag);

        if ((flag & 1) || !actor_in_view_cone(angle, self, prefer, 0)) {
            if (can != 0) {
                RwV3d *p = self->attach ? actor_target_position(self->attach) : &self->pos;
                RwV3d a, b;

                a = *p;
                p = prefer->attach ? actor_target_position(prefer->attach) : &prefer->pos;
                b = *p;
                prefer_dist = vu0_distance(&a, &b);
            } else {
                prefer = 0;
            }
        } else if (can != 0) {
            return prefer;
        } else {
            prefer = 0;
        }
    }

    actor_query_around(&query, self, reach, 0.0f);
    actor_query_set_filter(&query, cls);
    actor_query_set_options(&query, 4);

    while ((cand = actor_query_iterate(&query)) != 0) {
        int in_cone, seen;
        float sight, wide;

        if (!actor_can_target(reach, self, cand, &dist, flag))
            continue;
        armor = (ActorArmor *)ACTOR_ARMOR(self);
        behind = 0;
        in_cone = dist <= (float)armor->field_14;
        sight = (float)armor->field_1c;
        reply = 0.0f;
        actor_send_message(cand, self, MSG_MOVE_SPEED, (int)&reply, 0);
        sight = sight * reply;
        armor = (ActorArmor *)ACTOR_ARMOR(self);
        wide = sight;
        if (!((float)armor->field_14 < sight))
            wide = (float)armor->field_14;
        seen = dist <= sight;
        if (in_cone && angle < 360.0f)
            in_cone = actor_in_view_cone(angle, self, cand, &behind);
        if (flag & 2)
            behind = 0;
        if (cand->kind == KIND_NPC) {
            if (ACTOR_FIELD(cand, int, 0x1dc) == 0)
                dist = dist + wide;
            else if (ACTOR_FIELD(cand, Actor *, 0x27c) == self)
                dist = dist - wide;
        } else if (self != controlled_actor) {
            if (ACTOR_FIELD(cand, Actor *, 0x27c) == self)
                dist = dist - wide;
        }
        if (in_cone) {
            if (dist < best_alt_dist) {
                best_alt = cand;
                best_alt_dist = dist;
            }
            if ((flag & 1) && cand != prefer && prefer_dist <= dist && dist < best_cone_dist) {
                best_cone = cand;
                best_cone_dist = dist;
            }
        } else if (seen || behind != 0) {
            if (dist < best_far_dist) {
                best_far = cand;
                best_far_dist = dist;
            }
        }
    }
    if (best_cone != 0)
        best_far = best_cone;
    else if (best_alt != 0)
        best_far = best_alt;
    if (best_far == 0 && prefer != 0 && ACTOR_FIELD(prefer, int, 0x270) == CREATURE_STATE_DEAD_FADE)
        return 0;
    return best_far != 0 ? best_far : prefer;
}

/* The original reads $f27 as its caller left it when `prefer` is 0 (its
 * distance to the preferred actor stays unset; verified from the disassembly,
 * trap 13): the wrapper captures it on entry and hands it on. */
Actor *actor_find_target(Actor *self, int cls, Actor *prefer, int flag, float angle, float range)
{
    float f27_in;

    __asm__ volatile("mov.s %0, $f27" : "=f"(f27_in));
    return find_target(self, cls, prefer, flag, angle, range, f27_in);
}
