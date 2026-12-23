/* actor_face_point_full 0x18c460: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the vectors
 * are copied by an inline helper, the up axis in both arms of the attach test).
 * fills `out` with the orientation looking along `dir` for a full-3D turn. The up hint depends on turn_mode: bit 0
 * first runs actor_face_direction on a copy of dir (the result is overwritten), bit 1 runs actor_matrix_look_along
 * twice (the first rewrites dir and up), bit 4 takes the up hint from the actor's path point or up; then
 * actor_matrix_look_along. Returns its result (verified from the disassembly; roles inferred). */
#include "actor.h"
#include "camera_actor.h"
#include "chase.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int actor_face_point_full(Actor *actor, RwMatrix *out, RwV3d *dir)
{
    RwV3d up;
    RwV3d copy;
    RwV3d up2;

    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    if (actor->turn_mode & 1) {
        copy_vec3(&copy, dir);
        copy_vec3(&up2, &up);
        actor_face_direction(out, &copy, &up2);
    } else if (actor->turn_mode & 2) {
        actor_matrix_look_along(out, dir, &up);
    } else if (actor->turn_mode & 4) {
        if (actor->attach)
            copy_vec3(&copy, &((RwMatrix *)path_point_position(actor->attach))->up);
        else
            copy_vec3(&copy, &actor->up);
        copy_vec3(&up, &copy);
    }
    return actor_matrix_look_along(out, dir, &up);
}
