/* actor_point_ahead 0x192d00: UNCHECKED (match_check.py: NO MATCH, 31 words differ, ours 59 words, original 59; the body from the forward copy to the offset multiplies is the original's, but the take path's first forward load and the position loads are scheduled differently: the original loads forward.x inside each arm and position.z in the call's delay slot, ours loads them at the joins, and the address-taken forward leaves from in v1 where the original uses v0).
 * The point `distance` ahead of the actor: its forward vector (the attached path point's matrix row at +0x20, else
 * Actor.forward at +0x80) times the distance, added to its position (actor_target_position of the attachment,
 * else Actor.pos). Written through a0 (as a hidden struct-return pointer would be; v0 is not set) (verified from the disassembly).
 * The three vectors live on the stack as the original's do (forward at sp+0x20, offset at sp+0x10, the result
 * copy at sp+0): the multiplies re-read `forward` after the copy. */
#include "path.h"
#include "camera_actor.h"

void actor_point_ahead(RwV3d *out, Actor *actor, float distance)
{
    RwV3d point;
    RwV3d offset;
    RwV3d forward;
    RwV3d *from;
    RwV3d *f;
    RwV3d *position;

    from = actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 32) : &actor->forward;
    f = &forward;
    f->x = from->x;
    f->y = from->y;
    f->z = from->z;
    offset.x = distance * forward.x;
    offset.y = distance * forward.y;
    offset.z = distance * forward.z;
    position = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    out->x = point.x = offset.x + position->x;
    out->y = point.y = offset.y + position->y;
    out->z = point.z = offset.z + position->z;
}
