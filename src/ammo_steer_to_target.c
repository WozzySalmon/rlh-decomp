/* ammo_steer_to_target 0x14c538: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the scaled
 * forward axis and the offset are read into named locals in the original's interleaving, and two empty asm uses of
 * the x and y products hold them live so their stores land where the original has them).
 * The step of a projectile steered at its target (flag 0x400). Asks the target (AMMO_TARGET) for its aim point
 * (message 0x7e), takes the unit vector from the projectile's position (attach point or own) to it, adds the
 * projectile's forward axis (the attach matrix's at row, or its own forward) scaled by the record's f54,
 * normalises the sum, turns the projectile to it with weapon_orient_to_direction when flag 0x100 is set, and
 * writes the step (that direction x speed / 30) to `out`. Returns `out` (verified from the words; the roles
 * inferred). `fwd.x` is set inside both arms: that is what makes the original's per-arm x load. */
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
    /* nudge: the original keeps the n.x copy in $f6 and adds the scaled forward back into it. */
    register float nx asm("$f6");
    /* nudge: the head's fwd.z load stays in $f1. */
    register float hz asm("$f1");
    /* nudge: the original reads forward.z into $f3 for the z product. */
    register float fwz asm("$f3");
    /* nudge: and puts the z sum in the register the product then frees. */
    register float sz asm("$f3");
    float fwx, fwy, ty, tz;         /* the forward axis and the offset vector, as read */
    float swx, swy, swz;            /* the forward axis scaled by the record's f54 */
    float sx, sy;                   /* the x and y sums */

    if (ammo->attach)
        p = actor_target_position(ammo->attach);
    else
        p = &ammo->pos;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    if (ammo->attach) {
        p = (RwV3d *)((char *)path_point_position(ammo->attach) + 32);
        fwd.x = p->x;
        fwd.y = p->y;
    } else {
        p = &ammo->forward;
        fwd.x = p->x;
        fwd.y = p->y;
    }
    hz = p->z;
    fwd.z = hz;
    /* nudge: without it the compiler sinks the fwd.y/fwd.z copies past the call's argument setup; the
     * original stores each next to its load. */
    __asm__("" : : "m"(fwd.z));
    actor_send_message(AMMO_TARGET(ammo), ammo, 0x7e, (int)&aim, 0);
    diff.x = aim.x - pos.x;
    diff.y = aim.y - pos.y;
    diff.z = aim.z - pos.z;
    n.x = diff.x;
    pn = &n;
    pn->y = diff.y;
    pn->z = diff.z;
    unit_vector(pn);
    nx = n.x;
    diff.x = nx;
    pw = &w;
    s = r->f54;
    /* The scaled forward axis and the offset: the reads, the products and the sums are named locals so
     * that the original's interleaving of its loads, products and stores comes out (verified). */
    fwx = fwd.x;
    ty = pn->y;
    fwy = fwd.y;
    swx = s * fwx;
    fwz = fwd.z;
    diff.y = ty;
    swy = s * fwy;
    swz = s * fwz;
    tz = pn->z;
    /* nudge: one more use of out, so it outranks the record pointer for $s1 (the original keeps out in s1,
     * the record in s2). */
    __asm__ __volatile__("" : : "r"(out));
    sx = swx + nx;
    sy = swy + ty;
    /* nudge: keeps the x product live past the y sum, so that its store lands after it. */
    asm volatile("" : : "f"(swx));
    w.x = swx;
    /* nudge: keeps the x product's store (the original stores w.x twice). */
    asm volatile("" : : "m"(w.x));
    sz = swz + tz;
    diff.z = tz;
    w.x = sx;
    /* nudge: keeps the y product live past the x sum's store, so that its store lands after the
     * offset vector's z store. */
    asm volatile("" : : "f"(swy));
    w.y = swy;
    n.z = sz;
    w.z = swz;
    n.x = sx;
    n.y = sy;
    pw->y = n.y;
    /* nudge: the tied volatile asm emits no instruction; it holds the store order of the x sum and the y
     * product. */
    asm volatile("" : "=m"(w.x) : "0"(w.x));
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
