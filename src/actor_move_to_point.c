/* actor_move_to_point 0x193f40: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the copy is three
 * member stores through a pointer to the target, which keeps the base in a register and leaves x at the direct
 * offset).
 * Script action: copies path point `action->point` into the actor's move target (+0x280) and sends
 * the actor message 0x1c with the action as data (inferred from the notes; the copy and the call
 * verified). */
#include "path.h"

void actor_move_to_point(Actor *actor, PathAction *action)
{
    RwV3d *point = path_point_by_index(action->point);
    RwV3d *move = &ACTOR_MOVE_TARGET(actor);

    move->x = point->x;
    move->y = point->y;
    move->z = point->z;
    actor_send_message(actor, 0, 0x1c, (int)action, 0);
}
