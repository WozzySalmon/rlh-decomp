/* boss58_fire 0x10a338: UNCHECKED (match_check.py: NO MATCH, 84 words differ, ours 138 words, original 138; the forward vector and the muzzle-message block are now the original's word for word; from the back vector's two arms on, ours negates and stores a word at a time where the original batches the three negations and shares the last store, and the sin/cos, aim and dir blocks' registers and order differ).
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
    RwV3d *p, *pv;
    float s, c;
    int n;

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
        p = (RwV3d *)path_point_position(creature->attach);
        back.z = -p->z; back.x = -p->x; back.y = -p->y;
    } else {
        p = (RwV3d *)((char *)creature + 0x60);
        back.y = -p->y; back.x = -p->x; back.z = -p->z;
    }
    actor_send_message((Actor *)creature, 0, MSG_AIM_POINT, (int)&muzzle, 0);
    n = boss58_shots & TURN_MASK;
    s = sin_table[n];
    c = cos_table[n];
    dir.x = c * forward.x;
    dir.y = c * forward.y;
    dir.z = c * forward.z;
    scaled_back.y = s * back.y;
    scaled_back.z = s * back.z;
    scaled_back.x = s * back.x;
    aim.x = dir.x + scaled_back.x;
    aim.y = 0.0f;
    aim.z = dir.z + scaled_back.z;
    /* through a pointer so the compiler keeps the original's two stores of each dir word (verified: 3 stores to
       dir.x) instead of merging the fill and the copy */
    pv = &dir;
    pv->x = aim.x;
    pv->y = aim.y;
    pv->z = aim.z;

    boss_vu0_normalize_in_place(&dir);
    aim.x = dir.x; aim.y = dir.y; aim.z = dir.z;
    dir.x = dir.x + dir.x; dir.y = dir.y + dir.y; dir.z = dir.z + dir.z;
    muzzle.x = muzzle.x + dir.x; muzzle.y = muzzle.y + dir.y; muzzle.z = muzzle.z + dir.z;
    weapon_hitscan((Weapon *)boss58_weapon, &muzzle, &aim, 0, 0);
    boss58_shots += (int)rand_float_range(76.5f, 102.0f);
}
