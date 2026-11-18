/* boss58_fire 0x10a338: byte for byte the original's (match_check.py: MATCH, 2026-11-17, remaining pins and the
 * load barrier match the original's register allocation and order).
 * Fires boss 0x58's gun: takes the muzzle's forward and right axes (the attach point's matrix rows, or the boss's
 * own at +0x80 and +0x60), asks the boss for the muzzle point (message 126, into muzzle), aims along cos(n) x
 * forward - sin(n) x right flattened to the ground plane and normalised on VU0, where n is the shot counter
 * (boss58_shots & 0x7ff) through the sin and cos tables, moves the muzzle 2 along it, hitscans with the gun
 * (boss58_weapon) and advances the counter by a random 76.5 to 102.0 (verified: the arithmetic and calls; roles
 * inferred). */
#include "creature_update.h"
#include "weapon.h"
#include "rand.h"

OWN(0x40f59c, Actor *boss58_weapon);
OWN(0x40f5a0, int boss58_shots);

void boss58_fire(Creature *creature)
{
    RwV3d muzzle;
    RwV3d forward;
    RwV3d back;
    RwV3d aim;
    volatile RwV3d dir __attribute__((aligned(16)));
    RwV3d scaled_back;
    RwV3d *p;
    float fx, fz, fy;
    float bx, bz;
    register float by asm("$f7");
    register float s asm("$f2");
    float c;
    int n;
    float *sinp, *cosp;
    register float px asm("$f3");
    register float pz asm("$f6");
    register float sx asm("$f4");
    register float sz asm("$f5");
    float py;
    register float sy asm("$f2");
    register float ax asm("$f8");
    register float az asm("$f0");
    float dx, dy, dz;
    float mx, my;
    register float mz asm("$f5");
    register float ez asm("$f6");

    float ny;
    RwV3d *pv;
    /* nudge: the original keeps the forward x word in $f1; without the pin the allocator gives it $f0, which
       shifts the schedule of the whole first block (the pin is what makes it the original's) */
    register float fwd_x asm("$f1");
    /* each arm loads forward.x itself: that is the original's `beql` with the else arm's load in its delay slot */
    if (creature->attach) {
        p = (RwV3d *)((char *)path_point_position(creature->attach) + 32);
        fwd_x = p->x;
    } else {
        p = (RwV3d *)((char *)creature + 0x80);
        fwd_x = p->x;
    }
    forward.x = fwd_x;
    forward.y = p->y;
    forward.z = p->z;
    /* the right axis: the attach point's first row, or the boss's own; the negation order is the original's */
    if (creature->attach) {
        float nz, nx;
        float az, ax, ay;
        p = (RwV3d *)path_point_position(creature->attach);
        ax = p->x; ay = p->y; az = p->z;
        /* nudge: the barrier keeps the three loads ahead of the three negations, as in the original */
        asm volatile("" : : "f"(az), "f"(ax), "f"(ay));
        nz = -az; nx = -ax; ny = -ay;
        back.z = nz; back.x = nx;
    } else {
        float nx, nz;
        p = (RwV3d *)((char *)creature + 0x60);
        nx = -p->x; nz = -p->z; ny = -p->y;
        back.x = nx; back.z = nz;
    }
    back.y = ny;
    actor_send_message((Actor *)creature, 0, MSG_AIM_POINT, (int)&muzzle, 0);
    n = boss58_shots & TURN_MASK;
    cosp = (float *)cos_table; sinp = (float *)sin_table;
    c = cosp[n];
    s = sinp[n];
    fx = forward.x; fz = forward.z; bx = back.x; bz = back.z; fy = forward.y; by = back.y;
    /* nudge: the original keeps this store between the products; volatile only orders it, the value is 0 */
    *(volatile float *)&aim.y = 0.0f;
    px = c * fx;
    dir.x = px;
    pz = c * fz;
    dir.z = pz;
    sx = s * bx;
    scaled_back.x = sx;
    sz = s * bz;
    scaled_back.z = sz;
    py = c * fy;
    dir.y = py;
    sy = s * by;
    scaled_back.y = sy;
    ax = px + sx;
    aim.x = ax;
    az = pz + sz;
    aim.z = az;
    pv = (RwV3d *)&dir;
    dir.x = aim.x;
    pv->y = aim.y;
    pv->z = aim.z;
    /* the VU0 block normalises dir in place (the same words boss_vu0_normalize_in_place emits) */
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
        : : "r"(pv) : "memory");
    dx = dir.x;
    aim.x = dx;
    dx = dx + dx;
    dy = pv->y;
    mx = muzzle.x;
    aim.y = dy;
    dz = pv->z;
    *(float *)&dir.x = dx;
    ez = dz + dz;
    my = muzzle.y;
    mz = muzzle.z;
    dy = dy + dy;
    aim.z = dz;
    muzzle.x = mx + dx;
    *(float *)&dir.z = ez;
    *(float *)&dir.y = dy;
    muzzle.z = mz + ez;
    muzzle.y = my + dy;
    weapon_hitscan((Weapon *)boss58_weapon, &muzzle, &aim, 0, 0);
    boss58_shots += (int)rand_float_range(76.5f, 102.0f);
}
