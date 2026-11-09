/* ammo_steer_to_target 0x14c538: UNCHECKED (match_check.py: NO MATCH, 118 words differ, ours 138 words, original 137; the same words in the same order from the first call on, the differences are the register assignment (out/record in s1/s2 in the original), one delay-slot load and ours copying out to v0 at the end). the step of a projectile steered at its target (flag 0x400). Asks the target (AMMO_TARGET) for its aim point (message 0x7e), takes the unit vector from the projectile's position (attach point or own) to it, adds the projectile's forward axis (the attach matrix's at row, or its own forward) scaled by the record's f54, normalises the sum, turns the projectile to it with weapon_orient_to_direction when flag 0x100 is set, and writes the step (that direction x speed / 30) to `out`. Returns `out` (verified from the words; the roles inferred). */
#include "ammo.h"
#include "attach.h"
#include "maths.h"

/* v must be 16-byte aligned with 16 bytes of room (lqc2 / sqc2 move all four words). */
static inline void unit_vector(RwV3d *v)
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
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(v) : "memory");
}

RwV3d *ammo_steer_to_target(RwV3d *out, Actor *ammo)
{
    RwV3d pos;
    RwV3d aim;
    RwV3d fwd;
    RwV3d diff;
    RwV3d n __attribute__((aligned(16)));
    RwV3d w __attribute__((aligned(16)));
    RwV3d *p, *pn, *pw;
    AmmoRecord *r = &((Ammo *)ammo)->r;
    float s, k;

    if (ammo->attach)
        p = actor_target_position(ammo->attach);
    else
        p = &ammo->pos;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    if (ammo->attach)
        p = (RwV3d *)((char *)path_point_position(ammo->attach) + 32);
    else
        p = &ammo->forward;
    fwd.x = p->x;
    fwd.y = p->y;
    fwd.z = p->z;
    actor_send_message(AMMO_TARGET(ammo), ammo, 0x7e, (int)&aim, 0);
    diff.x = aim.x - pos.x;
    diff.y = aim.y - pos.y;
    diff.z = aim.z - pos.z;
    n.x = diff.x;
    pn = &n;
    pn->y = diff.y;
    pn->z = diff.z;
    unit_vector(pn);
    diff.x = n.x;
    diff.y = pn->y;
    diff.z = pn->z;
    s = r->f54;
    w.x = s * fwd.x;
    w.y = s * fwd.y;
    w.z = s * fwd.z;
    n.x = n.x + w.x;
    n.y = pn->y + w.y;
    n.z = pn->z + w.z;
    w.x = n.x;
    pw = &w;
    pw->y = n.y;
    pw->z = n.z;
    unit_vector(pw);
    n.x = w.x;
    n.y = pw->y;
    n.z = pw->z;
    k = r->speed * 0.033333335f;
    w.x = k * n.x;
    w.y = k * n.y;
    w.z = k * n.z;
    if (r->flags & 0x100)
        weapon_orient_to_direction(ammo, &n);
    out->x = w.x;
    out->y = w.y;
    out->z = w.z;
    return out;
}
