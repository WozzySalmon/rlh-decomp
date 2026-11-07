/* actor_move_to_point 0x193f40: script action: copies path point
 * `action->point` into the actor's move target (+0x280) and sends the
 * actor message 0x1c with the action as data (inferred from the notes;
 * the copy and the call verified). */
#include "path.h"

void actor_move_to_point(Actor *actor, PathAction *action)
{
    RwV3d *point = path_point_by_index(action->point);

    ACTOR_MOVE_TARGET(actor) = *point;
    actor_send_message(actor, 0, 0x1c, (int)action, 0);
}
