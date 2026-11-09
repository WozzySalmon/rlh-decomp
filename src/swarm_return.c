/* swarm_return 0x1448a0: UNCHECKED (match_check.py: NO MATCH, 150 words differ, ours 177 words, original 188; the stack slots and the calls are the original's, but the length's copy into its aligned temporary is scheduled differently (the original reloads dir.z from memory), the hive position pointer lands in v0 not v1, and everything after is shifted)
 * State 3 of a swarm member: flies back to its hive (verified from the disassembly; roles inferred). The target is the hive's position lifted by the member's scale (data +0x19c). When the member is within +0x1a0 of it the step returns 1. Otherwise it turns toward the target: the new facing is the unit vector of (10 x its own forward axis + the unit vector to the target), it moves along its old forward axis by its speed (+0x198) and returns 0. */
#include "vermin.h"
#include "attach.h"
#include "maths.h"
#include "player.h"
#include "boss.h"

int swarm_return(Actor *actor)
{
    char *d = (char *)actor + 0x168;
    RwV3d cur, hive, dir;
    RwV3d *p;
    RwV3d *hp;
    RwV3d *fwd;
    Actor *owner;
    float len;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    cur.x = p->x;
    cur.y = p->y;
    cur.z = p->z;
    owner = *(Actor **)(d + 0x24);
    hp = owner->attach ? actor_target_position(owner->attach) : &owner->pos;
    hive.x = hp->x;
    hive.y = hp->y;
    hive.z = hp->z;
    hive.y = hive.y + *(float *)(d + 0x34);
    dir.x = hive.x - cur.x;
    dir.y = hive.y - cur.y;
    dir.z = hive.z - cur.z;
    len = boss_vu0_vec3_length(&dir);
    if (len < *(float *)(d + 0x38))
        return 1;
    dir.x = dir.x / len;
    dir.y = dir.y / len;
    dir.z = dir.z / len;
    {
        RwV3d axis, face;
        RwV3d turn __attribute__((aligned(16)));

        if (actor->attach) {
            p = (RwV3d *)((char *)path_point_position(actor->attach) + 32);
            fwd = &actor->forward;
            axis.x = p->x; axis.y = p->y; axis.z = p->z;
        } else {
            fwd = &actor->forward;
            axis.x = fwd->x; axis.y = fwd->y; axis.z = fwd->z;
        }
        turn.x = axis.x * 10.0f + dir.x;
        turn.y = axis.y * 10.0f + dir.y;
        turn.z = axis.z * 10.0f + dir.z;
        boss_vu0_normalize_in_place(&turn);
        face.x = turn.x; face.y = turn.y; face.z = turn.z;
        {
            RwMatrix mat;
            RwV3d *row;

            matrix_from_direction(&mat, &face);
            row = &actor->right;

            row->x = mat.right.x; row->y = mat.right.y; row->z = mat.right.z;
            actor->flags |= 0x40000;
            row = &actor->up;
            row->x = mat.up.x; row->y = mat.up.y; row->z = mat.up.z;
            fwd->x = mat.at.x; fwd->y = mat.at.y; fwd->z = mat.at.z;
        }
        {
            float speed = *(float *)(d + 0x30);
            float mx = speed * axis.x, my = speed * axis.y, mz = speed * axis.z;

            cur.x = cur.x + mx;
            cur.y = cur.y + my;
            cur.z = cur.z + mz;
        }
    }
    actor_set_body_position(actor, &cur);
    return 0;
}
