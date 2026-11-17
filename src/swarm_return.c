/* swarm_return 0x1448a0: UNCHECKED (match_check.py: NO MATCH, 84 words differ, ours 188 words, original 188; the scaled 10x axis now stays in its own vector while the sums go to the facing, the normalize copies through a scratch slot and reloads face.z (a +m nudge), and the length's copy reloads dir.z, so the word count is the original's; the scratch slot and the frame (240 against 224) and axis.z's float register still differ).
 * The hive position pointer is pinned to $3: nothing else gave the original's v1 there (the ternary's result
 * otherwise lands in the call's own v0, and then the load of hp->x is copied into the branch delay slot instead of
 * the pointer being copied).
 * State 3 of a swarm member: flies back to its hive (verified from the disassembly; roles inferred). The target is the hive's position lifted by the member's scale (data +0x19c). When the member is within +0x1a0 of it the step returns 1. Otherwise it turns toward the target: the new facing is the unit vector of (10 x its own forward axis + the unit vector to the target), it moves along its old forward axis by its speed (+0x198) and returns 0. */
#include "vermin.h"
#include "attach.h"
#include "maths.h"
#include "player.h"
#include "boss.h"

/* VU0 length through an aligned copy of *v (the vector's copy is the original's: as boss.h's
 * boss_vu0_vec3_length, but the copy is reached through a pointer, which is what the original's stores show). */
static __inline__ float length_of(const RwV3d *v)
{
    float slot[4] __attribute__((aligned(16)));
    RwV3d *t = (RwV3d *)slot;
    float r;

    t->x = v->x;
    t->y = v->y;
    t->z = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(t) : "$2", "memory");
    return r;
}

/* The unit vector of *v on VU0, through an aligned copy in a scratch slot that is copied back into *v (the
 * original normalizes a copy, not the facing vector itself). */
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

int swarm_return(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    RwV3d cur, hive, dir;
    RwV3d *p;
    register RwV3d *hp asm("$3");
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
    asm volatile("" : "+m"(dir.z));   /* nudge: the original reloads dir.z from its slot for the copy */
    len = length_of(&dir);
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
        turn.x = axis.x * 10.0f;
        turn.y = axis.y * 10.0f;
        turn.z = axis.z * 10.0f;
        face.x = turn.x + dir.x;
        face.y = turn.y + dir.y;
        face.z = turn.z + dir.z;
        asm volatile("" : "+m"(face.z));  /* nudge: the original reloads face.z from its slot for the copy; no instruction */
        unit_vector(&face);
        {
            RwMatrix mat;
            RwV3d *row;

            matrix_from_direction(&mat, &face);
            row = &actor->right;

            row->x = mat.right.x; row->y = mat.right.y; row->z = mat.right.z;
            actor->flags2 |= 0x40000;
            row = &actor->up;
            row->x = mat.up.x; row->y = mat.up.y; row->z = mat.up.z;
            fwd->x = mat.at.x; fwd->y = mat.at.y; fwd->z = mat.at.z;
        }
        {
            float speed = *(float *)(d + 0x30);

            turn.x = speed * axis.x;
            turn.y = speed * axis.y;
            turn.z = speed * axis.z;
            cur.x = cur.x + turn.x;
            cur.y = cur.y + turn.y;
            cur.z = cur.z + turn.z;
        }
    }
    actor_set_body_position(actor, &cur);
    return 0;
}
