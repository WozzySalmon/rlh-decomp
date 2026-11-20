/* actor_face_point_full 0x18c460: UNCHECKED (match_check.py: NO MATCH, 22 words differ, ours 68 words, original
 * 71; the facing read keeps the vector's x in $f0 where the original has $f1 (the pattern of actor_aim_at_target),
 * and the second copy of the point is forwarded from registers where the original stores it and loads it back from
 * the stack (3 words shorter there); 2026-11-20: was a forced match, its two register pins and empty asm dropped
 * by the owner's rule of 2026-11-19). The forced match's notes: x copied inside each arm of the attach test,
 * a register pin to put it in $f1, and an empty asm so the second copy reloads the stack.
 * fills `out` with the orientation looking along `dir` for a full-3D turn. The up hint depends on turn_mode: bit 0
 * first runs actor_face_direction on a copy of dir (the result is overwritten), bit 1 runs actor_matrix_look_along
 * twice (the first rewrites dir and up), bit 4 takes the up hint from the actor's path point or up; then
 * actor_matrix_look_along. Returns its result (verified from the disassembly; roles inferred). */
#include "actor.h"
#include "camera_actor.h"
#include "chase.h"

int actor_face_point_full(Actor *actor, RwMatrix *out, RwV3d *dir)
{
    RwV3d up;
    RwV3d copy;
    RwV3d up2;
    RwV3d *p;
    float x;

    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    if (actor->turn_mode & 1) {
        copy.x = dir->x;
        copy.y = dir->y;
        copy.z = dir->z;
        up2.x = up.x;
        up2.y = up.y;
        up2.z = up.z;
        actor_face_direction(out, &copy, &up2);
    } else if (actor->turn_mode & 2) {
        actor_matrix_look_along(out, dir, &up);
    } else if (actor->turn_mode & 4) {
        if (actor->attach) {
            p = (RwV3d *)((char *)path_point_position(actor->attach) + 0x10);
            x = p->x;
        } else {
            x = actor->up.x;
            p = &actor->up;
        }
        copy.x = x;
        copy.y = p->y;
        copy.z = p->z;
        up.x = copy.x;
        up.y = copy.y;
        up.z = copy.z;
    }
    return actor_matrix_look_along(out, dir, &up);
}
