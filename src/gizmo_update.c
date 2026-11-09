/* gizmo_update 0x12c478: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Per-frame update of the spinning gizmo prop (verified): on its first update (flag 2) sets the float at its data
 * start to 1.0; turns it 11 steps about Y and 17 about Z each update. */
#include "gameplay.h"
#include "player.h"

void gizmo_update(Actor *actor)
{
    if (actor->flags & 2)
        *(float *)((char *)actor + 0x168) = 1.0f;
    actor_rotate_y(actor, 11);
    actor_rotate_z(actor, 17);
}
