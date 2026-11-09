/* boss58_fire 0x10a338: UNCHECKED (match_check.py: NO MATCH, 127 words differ, ours 128 words, original 138; the frame (128) and slots are the original's, but the first vector (the attach test) is scheduled differently and the direction arithmetic uses other temporaries). Fires boss 0x58's gun: takes the muzzle's forward and right axes (the attach point's matrix rows, or the boss's own at +0x80 and +0x60), asks the boss for the muzzle point (message 126, into muzzle), aims along cos(n) x forward - sin(n) x right flattened to the ground plane and normalised on VU0, where n is the shot counter (boss58_shots & 0x7ff) through the sin and cos tables, moves the muzzle 2 along it, hitscans with the gun (boss58_weapon) and advances the counter by a random 76.5 to 102.0 (verified: the arithmetic and calls; roles inferred). */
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
    float s, c;
    int n;

    if (creature->attach)
        p = (RwV3d *)((char *)path_point_position(creature->attach) + 32);
    else
        p = (RwV3d *)((char *)creature + 0x80);
    forward.x = p->x; forward.y = p->y; forward.z = p->z;
    if (creature->attach) {
        p = (RwV3d *)path_point_position(creature->attach);
        back.z = -p->z; back.x = -p->x; back.y = -p->y;
    } else {
        p = (RwV3d *)((char *)creature + 0x60);
        back.x = -p->x; back.z = -p->z; back.y = -p->y;
    }
    actor_send_message((Actor *)creature, 0, 126, (int)&muzzle, 0);
    n = boss58_shots & TURN_MASK;
    s = sin_table[n];
    c = cos_table[n];
    dir.x = c * forward.x; dir.y = c * forward.y; dir.z = c * forward.z;
    scaled_back.x = s * back.x; scaled_back.y = s * back.y; scaled_back.z = s * back.z;
    aim.x = dir.x + scaled_back.x;
    aim.y = 0.0f;
    aim.z = dir.z + scaled_back.z;
    dir.x = aim.x; dir.y = aim.y; dir.z = aim.z;
    boss_vu0_normalize_in_place(&dir);
    aim.x = dir.x; aim.y = dir.y; aim.z = dir.z;
    dir.x = dir.x + dir.x; dir.y = dir.y + dir.y; dir.z = dir.z + dir.z;
    muzzle.x = muzzle.x + dir.x; muzzle.y = muzzle.y + dir.y; muzzle.z = muzzle.z + dir.z;
    weapon_hitscan((Weapon *)boss58_weapon, &muzzle, &aim, 0, 0);
    boss58_shots += (int)rand_float_range(76.5f, 102.0f);
}
