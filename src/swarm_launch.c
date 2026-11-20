/* swarm_launch 0x144238: UNCHECKED (match_check.py: NO MATCH, 102 words differ, ours 202 words, original 206;
 * without them the registers and the order of the loads and stores differ from +0x130 on (not looked into further:
 * a large difference, left for the matching pass); 2026-11-20: was a forced match, its five register pins and four
 * empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: the VU0 slot's x store was
 * moved ahead of the direction stores, the direction and turn blocks kept the original's float registers, the
 * matrix rows came from a file-local inline copy, and the last return stayed a branch.
 * State 1 of a swarm member: the launch (verified from the disassembly; roles inferred). Starts clip 84 (once) if it is not the current clip. While it is below the hive's height (the hive's y + the member's scale + half its +0x1a0) it climbs by its speed (+0x198) and the step reports not done. It asks its target (+0x27c) for its position (message 0x7e) and turns flat toward it: the new facing is the unit vector of (10 x the forward axis + the flat unit direction to the target) until the forward axis is within the cosine 0.999 of the direction (0x3f7fbe77, verified; the C had 0.998 until 2026-11-14), when the turn is done. Returns 1 when it neither climbed this step nor still had to turn, else 0.
 * The forward axis is read from the attached path point's matrix row `at` (+0x20) or the actor's forward: the original loads the row's x by its matrix offset and then takes the row's address for y and z (verified: its lwc1 32(v0) then 4(v0) form), which is why the C takes `&m->at` after reading `m->at.x`. */
#include "vermin.h"
#include "attach.h"
#include "maths.h"
#include "player.h"
#include "boss.h"

/* unit vector on VU0 (vrsqrt) through a 16-byte aligned scratch slot reached by a register, as the original does inline
 * (verified). A macro, so the slot pointer is a variable of its own (an inline function folds it away and the
 * register-based y and z accesses are lost). The slot is a local the caller names (a stack slot reused later).
 * The direction variant leaves slot.x to the caller: the original stores it before the direction components. */
#define UNIT_VECTOR_DIR(vec, slotp, between)                \
    do {                                                \
        RwV3d *t = (slotp);                              \
        t->y = (vec)->y;                                \
        t->z = (vec)->z;                                \
        __asm__ __volatile__(                           \
            "lqc2 $vf5, 0(%0)\n\t"                      \
            "vmul.xyz $vf4, $vf5, $vf5\n\t"             \
            "vaddy.x $vf4, $vf4, $vf4\n\t"              \
            "vaddz.x $vf4, $vf4, $vf4\n\t"              \
            "vrsqrt Q, $vf0w, $vf4x\n\t"                \
            "vwaitq\n\t"                                \
            "vmulq.xyz $vf5, $vf5, Q\n\t"               \
            "vnop\n\t"                                  \
            "sqc2 $vf5, 0(%0)\n\t"                      \
            : : "r"(t) : "memory");                     \
        between;                                        \
        (vec)->x = t->x;                                \
        (vec)->y = t->y;                                \
        (vec)->z = t->z;                                \
    } while (0)

/* The three matrix rows are copied through a file-local inline, as the original does. */
static __inline__ void copy_axis(RwV3d *to, RwV3d *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

int swarm_launch(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    RwV3d cur, origin, hive, tpos;
    RwV3d dir;
    RwV3d axis __attribute__((aligned(16)));
    RwV3d face;
    RwV3d prod __attribute__((aligned(16)));
    RwMatrix mat;
    RwV3d *p;
    Actor *att;
    RwV3d *axisp;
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
        cur.y = cur.y + *(float *)(d + 0x30);
        actor_set_body_position(actor, &cur);
        done = 0;
    }
    actor_send_message(((Vermin *)actor)->attack_target, actor, 126, (int)&tpos, 0);
    axisp = &axis;
    {
        float cy;
        float cx;
        float cz;
        float dy;
        float dz;
        float tx;
        float tz;
        float dx;

        cy = cur.y;
        tx = tpos.x;
        cx = cur.x;
        dy = cy - cy;
        tz = tpos.z;
        cz = cur.z;
        dx = tx - cx;
        tpos.y = cy;
        dz = tz - cz;
        dir.y = dy;
        *(volatile float *)&axisp->x = dx; /* slot.x first, as the original's store order */
        dir.x = dx; dir.z = dz;
        UNIT_VECTOR_DIR(&dir, axisp, att = actor->attach);
        {
            RwMatrix *m;
            float dot;
            float axsrc;
            float ax;
            float ddx;
            float ay;
            float ddy;

            if (att) {
                m = path_point_position(att);
                axsrc = m->at.x; axis.x = axsrc;
                p = &m->at;
            } else {
                axsrc = actor->forward.x; axis.x = axsrc;
                p = &actor->forward;
            }
            axis.y = p->y;
            axis.z = p->z;
            ax = axis.x; ddx = dir.x;
            ay = axis.y; ddy = dir.y;
            dot = ax * ddx + ay * ddy + axis.z * dir.z;
            if (dot < 0.999f) {
                RwV3d *tv = &prod;
                float pz;
                float px;
                float py;
                float fz;
                float fx;
                float fy;
                float ten;

                ten = 10.0f;
                pz = axis.z * ten;
                px = axis.x * ten;
                py = axis.y * ten;
                *(volatile float *)&prod.z = pz; /* keep the product store before the sum */
                fz = pz + dir.z;
                fx = px + dir.x;
                *(volatile float *)&prod.x = px; /* keep the dead product store the original has */
                fy = py + dir.y;
                prod.y = py;
                face.z = fz; face.x = fx; face.y = fy;
                tv->x = face.x;
                tv->y = face.y;
                tv->z = face.z;
                boss_vu0_normalize_in_place(tv);
                face.x = tv->x; face.y = tv->y; face.z = tv->z;
                turned = 0;
                matrix_from_direction(&mat, &face);
                copy_axis(&actor->right, &mat.right);
                copy_axis(&actor->up, &mat.up);
                copy_axis(&actor->forward, &mat.at);
            }
        }
    }
    if (done) {
        return turned;
    }
    return 0;
}
