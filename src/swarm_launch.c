/* swarm_launch 0x144238: UNCHECKED (match_check.py: NO MATCH, 132 words differ, ours 192 words, original 206; the stack slots, calls and VU0 code are the original's; the scheduling of the climb step, the flat direction and the unit-vector copy differ: the original reloads dir.z from memory for its aligned copy)
 * State 1 of a swarm member: the launch (verified from the disassembly; roles inferred). Starts clip 84 (once) if it is not the current clip. While it is below the hive's height (the hive's y + the member's scale + half its +0x1a0) it climbs by its speed (+0x198) and the step reports not done. It asks its target (+0x27c) for its position (message 0x7e) and turns flat toward it: the new facing is the unit vector of (10 x the forward axis + the flat unit direction to the target) until the forward axis is within the cosine 0.998 of the direction, when the turn is done. Returns 1 when it neither climbed this step nor still had to turn, else 0. */
#include "vermin.h"
#include "attach.h"
#include "maths.h"
#include "player.h"
#include "boss.h"

/* unit vector on VU0 (vrsqrt) through a 16-byte aligned copy, as the original does inline (verified) */
static __inline__ void unit_vector(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v->x; t[1] = v->y; t[2] = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(t) : "memory");
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

int swarm_launch(Actor *actor)
{
    char *d = (char *)actor + 0x168;
    RwV3d cur, origin, hive, tpos;
    RwV3d *p;
    RwV3d *row;
    int done = 1;
    int turned = 1;
    float limit;

    if (*(int *)((char *)actor->anim + 16) != 84)
        actor_start_clip(actor, 84, 1);
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    cur.x = p->x;
    cur.y = p->y;
    cur.z = p->z;
    origin.x = cur.x;
    origin.y = cur.y;
    origin.z = cur.z;
    p = (*(Actor **)(d + 0x24))->attach ? actor_target_position((*(Actor **)(d + 0x24))->attach) : &(*(Actor **)(d + 0x24))->pos;
    hive.x = p->x;
    hive.y = p->y;
    hive.z = p->z;
    hive.y = hive.y + *(float *)(d + 0x34);
    limit = hive.y + *(float *)(d + 0x38) * 0.5f;
    if (cur.y < limit) {
        done = 0;
        cur.y = cur.y + *(float *)(d + 0x30);
        actor_set_body_position(actor, &cur);
    }
    actor_send_message(((Vermin *)actor)->attack_target, actor, 126, (int)&tpos, 0);
    {
        RwV3d dir;

        tpos.y = cur.y;
        dir.x = tpos.x - cur.x;
        dir.y = tpos.y - cur.y;
        dir.z = tpos.z - cur.z;
        unit_vector(&dir);
        {
            RwV3d axis;
            float dot;

            p = actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 32) : &actor->forward;
            axis.x = p->x; axis.y = p->y; axis.z = p->z;
            dot = axis.x * dir.x + axis.y * dir.y + axis.z * dir.z;
            if (dot < 0.998f) {
                RwV3d face;
                RwV3d turn;
                RwMatrix mat;

                turn.x = axis.x * 10.0f + dir.x;
                turn.y = axis.y * 10.0f + dir.y;
                turn.z = axis.z * 10.0f + dir.z;
                boss_vu0_normalize_in_place(&turn);
                face.x = turn.x; face.y = turn.y; face.z = turn.z;
                turned = 0;
                matrix_from_direction(&mat, &face);
                row = &actor->right;
                row->x = mat.right.x; row->y = mat.right.y; row->z = mat.right.z;
                row = &actor->up;
                row->x = mat.up.x; row->y = mat.up.y; row->z = mat.up.z;
                row = &actor->forward;
                row->x = mat.at.x; row->y = mat.at.y; row->z = mat.at.z;
            }
        }
    }
    return done ? turned : 0;
}
