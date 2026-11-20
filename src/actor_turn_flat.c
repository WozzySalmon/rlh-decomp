/* actor_turn_flat 0x18c580: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 207 words, original 207; the
 * facing vector's x is in f0 where the original has f1, and the dead y zero's store comes after the away branch
 * where the original has it in that branch's delay slot; 2026-11-20: was a forced match, its register pin and
 * empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: the rotation arm uses three
 * aligned ca/sv/perp blocks and the dead F.y zero is held after the F.z store by a memory barrier.
 * Turns the actor's facing about y toward `point` (away: from it) by at most `step` radians. The wanted direction
 * D is the flat, normalised offset (the opposite when away); the current F is the flat forward of the attachment's
 * path point or of the actor. Within `step` of D it takes D and returns 1; else F is rotated by +-step (sign from
 * F x D's y) through the sin/cos tables. The new facing goes through actor_face_direction with up = +y and its
 * three rows are copied into actor+0x60/0x70/0x80 (verified from the disassembly; the +0x70 row is the matrix's up
 * row, named `up` in actor.h). */
#include "npc.h"
#include "attach.h"
#include "camera_actor.h"
#include "chase.h"

/* *dst = *src, member by member (a struct assignment would use ldl/ldr). */
static __inline__ void v3copy(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int actor_turn_flat(Actor *actor, RwV3d *point, int away, float step)
{
    RwV3d pos;
    RwV3d D;
    float t[4] __attribute__((aligned(16)));   /* the VU0 block, then the flat forward F */
#define F (*(RwV3d *)t)
    float *pa = t;
    {
        RwV3d dir;     /* one scratch vector: the away negation, the cross, the turned vector, then the facing */
        RwMatrix out;
        RwV3d *src;
        int reached;

        v3copy(&pos, &actor->pos);
        D.x = point->x - pos.x;
        D.y = 0.0f;
        D.z = point->z - pos.z;
        t[0] = D.x;
        pa[1] = D.y;
        pa[2] = D.z;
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
            : : "r"(pa) : "memory");
        D.x = t[0];
        D.y = pa[1];
        D.z = pa[2];
        {
            float x;
            if (actor->attach) {
                src = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
                x = src->x;
            } else {
                src = &actor->forward;
                x = src->x;
            }
            F.x = x;
            F.y = src->y;
            F.z = src->z;
            F.y = 0.0f;
        }
        if (away) {
            dir.x = -D.x;
            dir.y = -D.y;
            dir.z = -D.z;
            D.x = dir.x;
            D.y = dir.y;
            D.z = dir.z;
        }
        reached = 0;
        if (vec3_angle_between(&F, &D) < step) {
            reached = 1;
            F.x = D.x;
            F.y = D.y;
            F.z = D.z;
        } else {
            float ca[4] __attribute__((aligned(16)));
            float sv[4] __attribute__((aligned(16)));
            float perp[4] __attribute__((aligned(16)));
            float sign, s, c, cy;
            int idx;

            dir.x = F.y * D.z - D.y * F.z;
            cy = -(F.x * D.z - D.x * F.z);
            dir.y = cy;
            dir.z = F.x * D.y - D.x * F.y;
            sign = (0.0f <= cy) ? 1.0f : -1.0f;
            idx = (int)(sign * step * 2048.0f / 6.2831855f) & TURN_MASK;
            c = cos_table[idx];
            s = sin_table[idx];
            ca[0] = c * F.x; ca[1] = c * F.y; ca[2] = c * F.z;
            perp[0] = F.z; perp[1] = 0.0f; perp[2] = -F.x;
            sv[0] = s * perp[0]; sv[1] = s * perp[1]; sv[2] = s * perp[2];
            dir.x = ca[0] + sv[0]; dir.y = ca[1] + sv[1]; dir.z = ca[2] + sv[2];
            F.x = dir.x; F.y = dir.y; F.z = dir.z;
        }
        dir.x = F.x;
        dir.y = F.y;
        dir.z = F.z;
        {
            RwV3d up;
            RwV3d *upu = &up;

            up.x = 0.0f;
            upu->y = 1.0f;
            up.z = 0.0f;
            if (actor_face_direction(&out, &dir, upu)) {
                v3copy(&actor->right, &out.right);
                v3copy(&actor->up, &out.up);
                v3copy(&actor->forward, &out.at);
                return reached;
            }
        }
        return 0;
    }
}
