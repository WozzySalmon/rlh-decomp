/* actor_face_point_full 0x18c460: byte for byte the original's (match_check.py: MATCH, 2026-11-12, x copied inside
 * each arm of the attach test, `register float x asm("$f1")` for its register, and an empty asm so the second copy
 * reloads the stack).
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
    register float x asm("$f1");   /* nudge: the original keeps this value in $f1 */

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
        asm volatile("" ::: "memory");   /* nudge: the original loads the second copy back from the stack, not forwarded */
        up.x = copy.x;
        up.y = copy.y;
        up.z = copy.z;
    }
    return actor_matrix_look_along(out, dir, &up);
}
