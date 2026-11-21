/* actor_face_point_full 0x18c460: UNCHECKED (match_check.py: NO MATCH, 14 words differ, ours 71 words, original
 * 71; the attach read keeps x in $f3 where the original has $f1, the point pointer uses a0 where the original has
 * v0, and copy.x is forwarded where the original reloads it).
 * The three components of the up hint are stored into copy and then read back through a float pointer into named
 * temporaries. That shape makes GCC store all three words before reading them back, with no asm barrier and no
 * change to what the function does. The order of the reads and writes is shaping only.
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
    float *pv;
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
        pv = (float *)&copy;
        { float t0 = pv[0], t1 = pv[1], t2 = pv[2];
          up.x = t0; up.y = t1; up.z = t2; }
    }
    return actor_matrix_look_along(out, dir, &up);
}
