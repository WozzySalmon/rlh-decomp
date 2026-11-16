/* actor_give_control 0x192398: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Takes control from `actor` (clears flag
 * 0x800000 and sends it message 0x94) and gives it to `target`, or to
 * the first player-kind actor of type 1 when there is none; the camera
 * follows it. */
#include "gameplay.h"
#include "actor_kind.h"
#include "npc.h"
#include "camera_scene.h"
#include "actor.h"

#define ACTOR_CONTROLLED 0x800000   /* inferred from this function */


void actor_give_control(Actor *actor, Actor *target)
{
    actor->flags &= ~ACTOR_CONTROLLED;
    actor_send_message(actor, target, 0x94, 0, 0);
    if (target == 0)
        target = actor_of_kind_type(KIND_PLAYER, 1);
    target->flags |= ACTOR_CONTROLLED;
    camera_set_follow_target(target);
    actor_set_controlled(target);
}
