/* swarm_attack 0x144570: UNCHECKED (match_check.py: NO MATCH, 172 words differ, ours 191 words, original 204; same
 * calls and stack slots up to the axis copy, then the original stores the axis and reloads it from memory for the
 * dot product where ours keeps it in registers, and the registers differ)
 * State 2 of a swarm member: flies at its target (the actor in +0x27c) and returns 1 when it is done (verified from the disassembly; roles inferred). It asks the target for its position (message 0x7e), builds the unit direction to it and its length, and asks the controlled actor (message 0x71). When that answers 0 and the target is within 1, it explodes (vermin_explode, size 1, damage the call's fifth argument +0x1a4), deletes itself and returns 0. When the target is behind it (dot with its forward axis below 0) it returns 1. Otherwise it turns toward the target as swarm_return does (new facing = unit vector of 10 x forward + direction), moves along the old forward axis by its speed (+0x198) and returns 0. */
#include "vermin.h"
#include "attach.h"
#include "maths.h"
#include "player.h"
#include "boss.h"

int swarm_attack(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    RwV3d cur, tpos, dir;
    RwV3d *p;
    RwV3d *fwd;
    RwV3d *ap;
    RwV3d *row;
    int reply;
    float len;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    cur.x = p->x;
    cur.y = p->y;
    cur.z = p->z;
    actor_send_message(((Vermin *)actor)->attack_target, actor, MSG_AIM_POINT, (int)&tpos, 0);
    dir.x = tpos.x - cur.x;
    dir.y = tpos.y - cur.y;
    dir.z = tpos.z - cur.z;
    len = boss_vu0_vec3_length(&dir);
    dir.x = dir.x / len;
    dir.y = dir.y / len;
    dir.z = dir.z / len;
    actor_send_message(controlled_actor, actor, MSG_IS_DOWN, (int)&reply, 0);
    if (reply == 0 && len <= 1.0f) {
        vermin_explode(1.0f, actor, *(int *)(d + 0x3c));
        actor_delete(actor);
        return 0;
    }
    {
        RwV3d axis, face;
        RwV3d turn __attribute__((aligned(16)));
        RwMatrix mat;
        float dot, ax;

        if (actor->attach) {
            ap = (RwV3d *)((char *)path_point_position(actor->attach) + 32);
            ax = ap->x;
        } else {
            ap = &actor->forward;
            ax = ap->x;
        }
        axis.x = ax; axis.y = ap->y; axis.z = ap->z;
        dot = dir.x * axis.x + dir.y * axis.y + dir.z * axis.z;
        if (dot < 0.0f)
            return 1;
        turn.x = axis.x * 10.0f + dir.x;
        turn.y = axis.y * 10.0f + dir.y;
        turn.z = axis.z * 10.0f + dir.z;
        boss_vu0_normalize_in_place(&turn);
        face.x = turn.x; face.y = turn.y; face.z = turn.z;
        matrix_from_direction(&mat, &face);
        row = &actor->right;
        row->x = mat.right.x; row->y = mat.right.y; row->z = mat.right.z;
        actor->flags |= 0x40000;
        row = &actor->up;
        row->x = mat.up.x; row->y = mat.up.y; row->z = mat.up.z;
        fwd = &actor->forward;
        fwd->x = mat.at.x; fwd->y = mat.at.y; fwd->z = mat.at.z;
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
