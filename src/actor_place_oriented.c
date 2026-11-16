/* actor_place_oriented 0x18d1a8: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the three
 * axis copies are one inline helper copy_axis(to, from) (x, y, z through the two pointers)).
 * Puts the actor at `pos` facing `forward` with `up` as its up axis (right = up x forward), then re-links its body
 * (verified). */
#include "player.h"
#include "scriptent.h"

/* one axis copied through two pointers (an inline helper, as the original has it: its stores go through a pointer per axis) */
static __inline__ void copy_axis(RwV3d *to, RwV3d *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

void actor_place_oriented(Actor *actor, RwV3d *pos, RwV3d *forward, RwV3d *up)
{
    RwV3d right;
    RwMatrix m;

    right.x = up->y * forward->z - up->z * forward->y;
    right.y = up->z * forward->x - up->x * forward->z;
    right.z = up->x * forward->y - up->y * forward->x;
    matrix_from_axes(&m, &right, up, forward);
    copy_axis(&actor->right, &m.right);
    copy_axis(&actor->up, &m.up);
    copy_axis(&actor->forward, &m.at);
    actor_set_body_position(actor, pos);
    body_sync_to_actor(actor);
}
