/* actor_point_ahead 0x192d00: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since forward.x is
 * loaded inside each arm of the attach test (a float local pinned to $f1), forward is stored directly with a
 * memory asm after the copy, and the position is read x, y, z into locals).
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
    RwV3d *position;
    float pz, py, px;
    /* nudge: the original loads this x in $f1 (y and z then take $f0 and $f1); no call between its set and its use */
    register float fx asm("$f1");

    if (actor->attach) {
        from = (RwV3d *)((char *)path_point_position(actor->attach) + 32);
        fx = from->x;
    } else {
        from = &actor->forward;
        fx = from->x;
    }
    forward.x = fx;
    forward.y = from->y;
    forward.z = from->z;
    /* nudge: the tied asm emits no instruction; it stops the multiplies reusing the copied values, so the
     * original re-reads forward from the stack. */
    asm volatile("" : "=m"(forward) : "0"(forward));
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
