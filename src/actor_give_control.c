/* actor_give_control 0x192398: takes control from `actor` (clears flag
 * 0x800000 and sends it message 0x94) and gives it to `target`, or to
 * the first player-kind actor of type 1 when there is none; the camera
 * follows it. */
#include "gameplay.h"

#define ACTOR_CONTROLLED 0x800000   /* inferred from this function */

Actor *actor_of_kind_type(int kind, int type);   /* 0x192cc0 */
void camera_set_follow_target(Actor *actor);     /* 0x1931e8 */
void actor_set_controlled(Actor *actor);         /* 0x192390 */

void actor_give_control(Actor *actor, Actor *target)
{
    actor->flags &= ~ACTOR_CONTROLLED;
    actor_send_message(actor, target, 0x94, 0, 0);
    if (target == 0)
        target = actor_of_kind_type(5, 1);
    target->flags |= ACTOR_CONTROLLED;
    camera_set_follow_target(target);
    actor_set_controlled(target);
}
