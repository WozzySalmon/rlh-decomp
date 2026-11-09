/* actor_set_position 0x18d120: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Copies the matrix's three rows (right, up, at) into the actor's (+0x60, +0x70, +0x80), then calls
 * actor_set_body_position with the position argument untouched and ends with a tail call to body_sync_to_actor
 * (verified from the disassembly). The position itself is not copied here: actor_set_body_position moves the
 * body (role inferred). */
#include "script_actions.h"
#include "player.h"
#include "scriptent.h"

void actor_set_position(Actor *actor, RwV3d *position, RwMatrix *matrix)
{
    RwV3d *up_from = &matrix->up;
    RwV3d *at_from = &matrix->at;
    RwV3d *right_to = &actor->right;
    RwV3d *up_to = &actor->up;
    RwV3d *at_to = &actor->forward;

    right_to->x = matrix->right.x;
    right_to->y = matrix->right.y;
    right_to->z = matrix->right.z;
    up_to->x = up_from->x;
    up_to->y = up_from->y;
    up_to->z = up_from->z;
    at_to->x = at_from->x;
    at_to->y = at_from->y;
    at_to->z = at_from->z;
    actor_set_body_position(actor, position);
    body_sync_to_actor(actor);
}
