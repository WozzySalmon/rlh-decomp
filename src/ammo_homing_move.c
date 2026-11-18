/* ammo_homing_move 0x14c760: UNCHECKED (match_check.py: NO MATCH, 420 words differ, ours 577 words, original 577;
 * block order: phase 0's float register and store order (its first subtraction is z where the original's is y, so
 * every register in the block is one place off), phase 1's own factor register and three extra reloads, phase 2's
 * e/g base shape (ours addresses g off the frame, 128(sp), the original off e's base, 16(v0))).
 * The step of a homing projectile (flag 0x1000), by its phase (actor +0x270, AMMO_ACTOR_0X270; the
 * `ammo_homing_phase` below). Writes the step (a position delta) to `out`; returns `out` (verified: v0). Position
 * and heading (forward axis, attach matrix row +0x20 or the actor's own) are taken first. Phases (verified from
 * the words, meanings inferred):
 *  0 approach: steer at the tangent point AMMO_AIM_POINT (the point heading + 10 x forward leads to), step = unit direction x speed / 30, turning the model when flag 0x100; once the point is within 1 unit in x and z, phase 1.
 *  1 circle the homing target (record +0x94) at the average of its radius floats (+0x14, +0x18) on its centre, height from +0x1c, +0x20; then, if the real target (AMMO_TARGET) is within 30 degrees ahead (cos 0.866) and the line to it is clear of the world, phase 2 and the closest distance resets.
 *  2 attack: ammo_steer_to_target's step; within 15 units and heading within 0.999 of the target (cos, the original's 0x3f7fbe77 at 0x14ce94), phase 3; and while it is closing keeps the closest distance, ending its life (life_frames = 0) once within the record's f30 and receding.
 *  3 dive: speed grows by 1/30 of itself per update, straight along the heading; the same closest-distance end test.
 * Other values leave the step unset. */
#include "ammo.h"
#include "attach.h"
#include "collision.h"
#include "maths.h"
#include "system.h"
#include "world.h"

OWN(0x40f8cc, float homing_closest_distance);   /* the least distance to the target seen so far by phases 2 and 3; phase 1 resets it to 1e37 (verified) */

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

/* The length of v on VU0 with the root left in v0 ($2) (verified). */
static inline float length_v0(RwV3d *v)
{
    float r;

    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(v) : "$2", "memory");
    return r;
}

/* The distance from *a to *b on VU0, each in a 16-byte slot, root through v0 ($2) (verified). */
static inline float distance_v0(RwV3d *a, RwV3d *b)
{
    float r;

    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(a), "r"(b) : "$2", "memory");
    return r;
}

RwV3d *ammo_homing_move(RwV3d *out, Actor *ammo)
{
    AmmoRecord *r = &((Ammo *)ammo)->r;
    RwV3d pos __attribute__((aligned(16)));
    RwV3d fwd __attribute__((aligned(16)));
    RwV3d step __attribute__((aligned(16)));
    RwV3d aim __attribute__((aligned(16)));
    RwV3d t __attribute__((aligned(16)));
    RwV3d w __attribute__((aligned(16)));
    RwV3d u __attribute__((aligned(16)));
    RwV3d e __attribute__((aligned(16)));
    RwV3d g __attribute__((aligned(16)));
    RwV3d *p, *q, *ap;   /* the other vector pointers are declared in the case that uses them: one declared out
                          * here stays live across the switch and takes a saved register the original gives to
                          * the record and to `out` */
    float k, len, dist, h;

    if (ammo->attach)
        p = actor_target_position(ammo->attach);
    else
        p = &ammo->pos;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    /* The original reads the first word through the unadjusted pointer (32(v0) / 128(s1), then addiu v0,
     * in the join branch's delay slot), so the load is in each arm and only the pointer becomes common. */
    {
        /* nudge: the original's first heading load lands in $f1, not $f0. */
        register float fx asm("$f1");
        if (ammo->attach) {
            q = path_point_position(ammo->attach);
            fx = ((RwV3d *)((char *)q + 32))->x;
            fwd.x = fx;
            p = (RwV3d *)((char *)q + 32);
        } else {
            fx = ammo->forward.x;
            fwd.x = fx;
            p = &ammo->forward;
        }
    }
    fwd.y = p->y;
    fwd.z = p->z;
    /* Says the copy is in memory here. Without it the compiler moves the phase load (lw v1,624) and the
     * constant 1 up into the middle of the copy and puts the pending store in the first test's delay slot;
     * the original copies all three, then tests, and fills the delay slot from case 1's first word. */
    __asm__ __volatile__("" : "=m"(fwd) : "0"(fwd));

    switch (AMMO_ACTOR_0X270(ammo)) {
    case 0: {
        RwV3d *pw;

        /* Through the struct's address the original builds s1+640 once and reads y and z off it (4(v0),
         * 8(v0)) while x stays folded into the base (640(s1)); and it subtracts y and z before x. */
        ap = &AMMO_AIM_POINT(ammo);
        aim.y = ap->y - pos.y;
        aim.z = ap->z - pos.z;
        aim.x = ap->x - pos.x;
        w.x = fwd.x * 10.0f;
        w.y = fwd.y * 10.0f;
        w.z = fwd.z * 10.0f;
        t.x = w.x + aim.x;
        t.y = w.y + aim.y;
        t.z = w.z + aim.z;
        w.x = t.x;
        pw = &w;
        pw->y = t.y;
        pw->z = t.z;
        unit_vector(pw);
        t.x = w.x;
        t.y = pw->y;
        t.z = pw->z;
        k = r->speed * 0.033333335f;
        step.x = k * t.x;
        step.y = k * t.y;
        step.z = k * t.z;
        w.x = step.x;
        w.y = step.y;
        w.z = step.z;
        if (r->flags & 0x100)
            weapon_orient_to_direction(ammo, &t);
        if (fabsf(aim.x) < 1.0f && fabsf(aim.z) < 1.0f)
            AMMO_ACTOR_0X270(ammo) = 1;
        break;
    }
    case 1: {
        RwV3d *pw, *pe;
        /* nudge: the original keeps the second normalized vector's base in $v1 and the flag word in $v0. */
        register RwV3d *pg asm("$3");
        register unsigned int flags asm("$2");
        Actor *target = r->homing_target;
        char *tr = (char *)target + 360;
        float ratio;

        if (target->attach) {
            p = actor_target_position(target->attach);
            aim.x = p->x;
        } else {
            p = &target->pos;
            aim.x = p->x;
        }
        aim.y = p->y;
        aim.z = p->z;
        k = r->speed * 0.033333335f;
        step.x = k * fwd.x;
        step.y = k * fwd.y;
        step.z = k * fwd.z;
        w.x = pos.x + step.x;
        w.y = pos.y + step.y;
        w.z = pos.z + step.z;
        h = (*(float *)(tr + 0x1c) + *(float *)(tr + 0x20)) * 0.5f;
        t.y = 0.0f;
        w.x = aim.x - w.x;
        w.z = aim.z - w.z;
        aim.y = aim.y + h;
        /* Order shaping only: the second radius average is computed before this arm's tail copies, as the
         * original's words have it; `h` is not read again until the test after length_v0. */
        h = (*(float *)(tr + 0x14) + *(float *)(tr + 0x18)) * 0.5f;
        t.z = w.z;
        pw = &w;
        pw->y = t.y;
        len = length_v0(pw);
        t.x = w.x;
        if (h < len) {
            ratio = len / h;
            w.x = aim.x + ratio * t.x;
            w.y = aim.y + ratio * t.y;
            w.z = aim.z + ratio * t.z;
            u.x = w.x - pos.x;
            u.y = w.y - pos.y;
            u.z = w.z - pos.z;
            e.x = u.x;
            pe = &e;
            pe->y = u.y;
            pe->z = u.z;
            unit_vector(pe);
            u.x = e.x;
            u.y = pe->y;
            u.z = pe->z;
            g.x = fwd.x * 20.0f;
            g.y = fwd.y * 20.0f;
            g.z = fwd.z * 20.0f;
            e.x = g.x + pe->x;
            e.y = t.y;
            e.z = g.z + pe->z;
            g.x = e.x;
            pg = &g;
            pg->y = t.y;
            pg->z = e.z;
            unit_vector(pg);
            e.x = g.x;
            e.y = pg->y;
            e.z = pg->z;
            step.x = k * g.x;
            step.y = k * pg->y;
            step.z = k * pg->z;
            g.x = step.x;
            g.y = step.y;
            g.z = step.z;
            flags = r->flags;
            if (flags & 0x100)
                weapon_orient_to_direction(ammo, &e);
        }
        if (AMMO_TARGET(ammo) == 0)
            break;
        actor_send_message(AMMO_TARGET(ammo), ammo, MSG_AIM_POINT, (int)&w, 0);
        u.x = w.x - pos.x;
        u.y = 0.0f;
        u.z = w.z - pos.z;
        e.x = u.x;
        pe = &e;
        pe->y = u.y;
        pe->z = u.z;
        unit_vector(pe);
        u.x = e.x;
        u.y = pe->y;
        u.z = pe->z;
        if (0.866f < fwd.x * u.x + fwd.y * u.y + fwd.z * u.z) {
            if (!collision_line_hits_world(world_sections[31].world, &pos, &w)) {
                AMMO_ACTOR_0X270(ammo) = 2;
                homing_closest_distance = 1e37f;
            }
        }
        break;
    }
    case 2: {
        RwV3d *pe, *pg, *q;

        ammo_steer_to_target(&aim, ammo);
        step.x = aim.x;
        step.y = aim.y;
        step.z = aim.z;
        actor_send_message(AMMO_TARGET(ammo), ammo, MSG_AIM_POINT, (int)&aim, 0);
        /* Dead here (nothing reads t afterwards), but the original stores it in this phase too, so it stays. */
        u.x = pos.x;
        u.y = pos.y;
        u.z = pos.z;
        w.z = aim.z;
        e.x = aim.x;
        pe = &e;
        pe->y = aim.y;
        pe->z = w.z;
        g.x = u.x;
        g.y = u.y;
        g.z = u.z;
        dist = distance_v0(&e, &g);
        t.x = aim.x - pos.x;
        t.y = aim.y - pos.y;
        t.z = aim.z - pos.z;
        w.x = aim.x;
        w.y = aim.y;
        t.x = t.x / dist;
        t.y = t.y / dist;
        t.z = t.z / dist;
        if (ammo->attach) {
            q = path_point_position(ammo->attach);
            w.x = ((RwV3d *)((char *)q + 32))->x;
            p = (RwV3d *)((char *)q + 32);
        } else {
            w.x = ammo->forward.x;
            p = &ammo->forward;
        }
        w.y = p->y;
        w.z = p->z;
        if (dist < 15.0f && 0.999f < t.x * w.x + t.y * w.y + t.z * w.z)
            AMMO_ACTOR_0X270(ammo) = 3;
        if (dist < r->f30 && homing_closest_distance < dist)
            r->life_frames = 0;
        else
            homing_closest_distance = dist;
        break;
    }
    case 3: {
        RwV3d *pe, *pg;
        /* nudge: the original keeps the per-frame factor in $f0 and the two heading words in $f1/$f4. */
        register float kk asm("$f0");
        register float fy asm("$f1");
        register float fz asm("$f4");

        kk = r->speed * 0.033333335f;
        fy = fwd.y;
        fz = fwd.z;
        aim.x = kk * fwd.x;
        aim.y = kk * fy;
        aim.z = kk * fz;
        step.x = aim.x;
        step.y = aim.y;
        step.z = aim.z;
        r->speed = r->speed + kk;
        actor_send_message(AMMO_TARGET(ammo), ammo, MSG_AIM_POINT, (int)&aim, 0);
        /* Dead here (nothing reads t afterwards), but the original stores it in this phase too, so it stays. */
        t.x = aim.x - pos.x;
        t.y = aim.y - pos.y;
        t.z = aim.z - pos.z;
        w.z = aim.z;
        u.x = pos.x;
        u.y = pos.y;
        u.z = pos.z;
        w.x = aim.x;
        w.y = aim.y;
        e.x = aim.x;
        pe = &e;
        pe->y = aim.y;
        g.x = u.x;
        /* Order shaping only: this store sits one statement later than e.y's; both write e and are read only by
         * distance_v0 below. */
        pe->z = w.z;
        g.y = u.y;
        g.z = u.z;
        dist = distance_v0(&e, &g);
        if (dist < r->f30 && homing_closest_distance < dist)
            r->life_frames = 0;
        else
            homing_closest_distance = dist;
        break;
    }
    }
    out->x = step.x;
    out->y = step.y;
    out->z = step.z;
    return out;
}
