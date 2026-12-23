/* actor_point_ahead 0x192d00: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the forward
 * axis is copied by an inline helper in both arms of the attach test and scaled by another, and the sum is worked
 * out before it is stored).
 * The point `distance` ahead of the actor: its forward vector (the attached path point's matrix row at +0x20, else
 * Actor.forward at +0x80) times the distance, added to its position (actor_target_position of the attachment, else
 * Actor.pos). Written through a0 (as a hidden struct-return pointer would be; v0 is not set) (verified from the
 * disassembly). The three vectors live on the stack as the original's do (forward at sp+0x20, offset at sp+0x10, the
 * result copy at sp+0): the multiplies re-read forward after the copy. */
#include "path.h"
#include "camera_actor.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

void actor_point_ahead(RwV3d *out, Actor *actor, float distance)
{
    RwV3d point;
    RwV3d offset;
    RwV3d forward;
    RwV3d *position;
    float x, y, z;

    if (actor->attach)
        copy_vec3(&forward, &((RwMatrix *)path_point_position(actor->attach))->at);
    else
        copy_vec3(&forward, &actor->forward);
    scale_vec3(&offset, &forward, distance);
    position = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    x = offset.x + position->x;
    y = offset.y + position->y;
    z = offset.z + position->z;
    out->x = point.x = x;
    out->y = point.y = y;
    out->z = point.z = z;
}
