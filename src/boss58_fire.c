/* boss58_fire 0x10a338: UNCHECKED (match_check.py: NO MATCH, 76 words differ, ours 137 words, original 138; the
 * float registers and the order of the loads and stores from the forward vector at +0x18 through the muzzle stores
 * still differ, and ours lacks the original's extra store before the rand_float_range call).
 * 2026-11-20: was a forced match; its twelve register pins, empty asms, volatile local and volatile cast were
 * dropped by the owner's rule of 2026-11-19. Reusing the product temporaries for the post-normalisation values
 * gives the allocator fewer live floats and takes 83 words down to 76 without any of those tricks.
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
    RwV3d dir __attribute__((aligned(16)));
    RwV3d scaled_back;
    RwV3d *p;
    float fx, fz, fy;
    float bx, bz;
    float by;
    float s;
    float c;
    int n;
    float *sinp, *cosp;
    float px;
    float pz;
    float sx;
    float sz;
    float py;
    float sy;
    float ax;
    float az;

    float ny;
    RwV3d *pv;
    float fwd_x;
    /* each arm loads forward.x itself: that is the original's `beql` with the else arm's load in its delay slot */
    if (creature->attach) {
        p = &((RwMatrix *)path_point_position(creature->attach))->at;
        fwd_x = p->x;
    } else {
        p = &((Actor *)creature)->forward;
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
        nz = -az; nx = -ax; ny = -ay;
        back.z = nz; back.x = nx;
    } else {
        float nx, nz;
        p = &creature->back_axis;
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
    *(float *)&aim.y = 0.0f;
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
    /* reuse the product temporaries: only nine float values are live at once (inferred from the original's
     * allocation) */
    by = dir.x;
    aim.x = by;
    by = by + by;
    az = pv->y;
    bz = muzzle.x;
    aim.y = az;
    fx = pv->z;
    *(float *)&dir.x = by;
    ax = fx + fx;
    fy = muzzle.y;
    bx = muzzle.z;
    az = az + az;
    aim.z = fx;
    muzzle.x = bz + by;
    *(float *)&dir.z = ax;
    *(float *)&dir.y = az;
    muzzle.z = bx + ax;
    muzzle.y = fy + az;
    weapon_hitscan((Weapon *)boss58_weapon, &muzzle, &aim, 0, 0);
    boss58_shots += (int)rand_float_range(76.5f, 102.0f);
}
