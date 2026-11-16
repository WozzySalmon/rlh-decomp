/* actor_copy_position 0x1adb20: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * position is copied through a dead stack `pos` and then out gets x, y, z in that order).
 * Copies an actor's position into `out`: its
 * attachment's target position when it has an attachment, else its own.
 * The copy goes through a stack `pos` (dead, kept as the original has it,
 * which is also its 48-byte frame), then out gets the same three values. */
#include "actor.h"
#include "attach.h"

void actor_copy_position(Actor *actor, RwV3d *out)
{
    RwV3d pos;
    RwV3d *p;

    if (!actor)
        return;
    if (!out)
        return;
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    out->x = pos.x;
    out->y = pos.y;
    out->z = pos.z;
}
