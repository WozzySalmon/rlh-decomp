/* actor_point_ahead 0x192d00: UNCHECKED (match_check.py: NO MATCH, 11 words differ, ours 59 words, original 59;
 * the attach arm's first forward load and the position loads are scheduled at the joins, and the copy's pointer is
 * v1 where the original has v0).
 * The point `distance` ahead of the actor: its forward vector (the attached path point's matrix row at +0x20, else
 * Actor.forward at +0x80) times the distance, added to its position (actor_target_position of the attachment,
 * else Actor.pos). Written through a0 (as a hidden struct-return pointer would be; v0 is not set) (verified from the disassembly).
 * The three vectors live on the stack as the original's do (forward at sp+0x20, offset at sp+0x10, the result
 * copy at sp+0): the multiplies re-read forward after the copy. Writing the copy through a float view of the same
 * local (an alias of forward) makes GCC store the three words and reload them for the multiplies. The position is
 * read into x, y, z locals, as the original does.
 */
#include "path.h"
#include "camera_actor.h"

void actor_point_ahead(RwV3d *out, Actor *actor, float distance)
{
    RwV3d point;
    RwV3d offset;
    RwV3d forward;
    RwV3d *from;
    float *fp;
    float px, py, pz;
    RwV3d *position;

    from = actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 32) : &actor->forward;
    fp = (float *)&forward;
    fp[0] = from->x;
    fp[1] = from->y;
    fp[2] = from->z;
    offset.x = distance * forward.x;
    offset.y = distance * forward.y;
    offset.z = distance * forward.z;
    position = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    px = position->x;
    py = position->y;
    pz = position->z;
    out->x = point.x = offset.x + px;
    out->y = point.y = offset.y + py;
    out->z = point.z = offset.z + pz;
}
