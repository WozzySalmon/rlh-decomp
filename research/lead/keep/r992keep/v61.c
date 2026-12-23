/* actor_turn_flat 0x18c580: turns the actor's facing about y toward `point` (away: from it) by at most `step`
 * radians. Working candidate. */
#include "npc.h"
#include "attach.h"
#include "camera_actor.h"
#include "chase.h"

/* VU0 unit normalise of one 16-byte block (verified from the original's nine words). */
static __inline__ void vu0_normalize_rsqrt(float *v)
{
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
        : : "r"(v) : "memory");
}

int actor_turn_flat(Actor *actor, RwV3d *point, int away, float step)
{
    RwV3d pos;
    RwV3d D;
    float t[4] __attribute__((aligned(16)));
#define F (*(RwV3d *)t)
    RwV3d dir;
    RwMatrix out;
    float ca[4] __attribute__((aligned(16))), sv[4] __attribute__((aligned(16))), perp[4] __attribute__((aligned(16)));
#define UP (*(RwV3d *)ca)
    register float *pa asm("$16");
    RwV3d *src;
    /* nudge: the original keeps the actor in s1 and away in s2 */
    register Actor *act asm("$17");
    register int aw asm("$18");
    register RwV3d *p asm("$2");
    register float fx asm("$f1");
    /* nudge: the original keeps point->z in f3 */
    register float ptz asm("$f3");
    int reached;
    float s, c, cy;
    int idx;
    act = actor;
    aw = away;
    pa = t;
    p = &act->pos;

    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    D.x = point->x - pos.x;
    D.y = 0.0f;
    ptz = point->z;
    D.z = ptz - pos.z;
    t[0] = D.x; pa[1] = D.y; pa[2] = D.z;
    vu0_normalize_rsqrt(pa);
    D.x = t[0]; D.y = pa[1]; D.z = pa[2];
    if (act->attach) {
        src = (RwV3d *)((char *)path_point_position(act->attach) + 0x20);
        fx = src->x; F.x = fx;
    } else {
        src = &act->forward;
        fx = src->x; F.x = fx;
    }
    F.y = src->y; F.z = src->z;
    F.y = 0.0f;
    if (away) {
        D.x = -D.x; D.y = -D.y; D.z = -D.z;
        dir.x = D.x; dir.y = D.y; dir.z = D.z;
    }
    reached = 0;
    if (vec3_angle_between(&F, &D) < step) {
        reached = 1;
        F.x = D.x; F.y = D.y; F.z = D.z;
    } else {
        float sign;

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
    dir.x = F.x; dir.y = F.y; dir.z = F.z;
    {
        RwV3d *upu = &UP;
        upu->x = 0.0f;
        upu->y = 1.0f;
        upu->z = 0.0f;
    }
    if (actor_face_direction(&out, &dir, &UP)) {
        RwV3d *r, *u, *f;
        act->right.x = out.right.x;
        r = &act->right;
        r->y = out.right.y;
        r->z = out.right.z;
        u = &act->up;
        u->x = out.up.x;
        u->y = out.up.y;
        u->z = out.up.z;
        f = &act->forward;
        f->x = out.at.x;
        f->y = out.at.y;
        f->z = out.at.z;
        return reached;
    }
    return 0;
}
