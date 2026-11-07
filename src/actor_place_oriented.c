/* actor_place_oriented 0x18d1a8: puts the actor at `pos` facing `forward` with `up` as its up axis (right = up x forward), then re-links its body (verified). */
#include "player.h"
#include "scriptent.h"

void actor_place_oriented(Actor *actor, RwV3d *pos, RwV3d *forward, RwV3d *up)
{
    RwV3d right;
    RwMatrix m;

    right.x = up->y * forward->z - up->z * forward->y;
    right.y = up->z * forward->x - up->x * forward->z;
    right.z = up->x * forward->y - up->y * forward->x;
    matrix_from_axes(&m, &right, up, forward);
    actor->right.x = m.right.x;
    actor->right.y = m.right.y;
    actor->right.z = m.right.z;
    actor->up.x = m.up.x;
    actor->up.y = m.up.y;
    actor->up.z = m.up.z;
    actor->forward.x = m.at.x;
    actor->forward.y = m.at.y;
    actor->forward.z = m.at.z;
    actor_set_body_position(actor, pos);
    body_sync_to_actor(actor);
}
