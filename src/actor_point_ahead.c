/* actor_point_ahead 0x192d00: UNCHECKED (match_check.py: NO MATCH, 47 words differ, ours 55 words, original 59; the original keeps the forward vector, the scaled
 * offset and the result in three stack vectors and reloads each (ours keeps most in registers); the output is written, then a dead stack copy).
 * The point `distance` ahead of the actor: its forward vector (the attached path point's matrix row at +0x20, else
 * Actor.forward at +0x80) times the distance, added to its position (actor_target_position of the attachment,
 * else Actor.pos). Written through a0 (as a hidden struct-return pointer would be; v0 is not set) (verified from the disassembly). */
#include "path.h"
#include "camera_actor.h"

void actor_point_ahead(RwV3d *out, Actor *actor, float distance)
{
    RwV3d forward;
    RwV3d offset;
    RwV3d point;
    RwV3d *from;
    RwV3d *position;

    from = actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 32) : &actor->forward;
    forward.x = from->x;
    forward.y = from->y;
    forward.z = from->z;
    offset.x = distance * forward.x;
    offset.y = distance * forward.y;
    offset.z = distance * forward.z;
    position = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    point.x = out->x = offset.x + position->x;
    point.y = out->y = offset.y + position->y;
    point.z = out->z = offset.z + position->z;
}
