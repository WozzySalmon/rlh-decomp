/* creature_gun_ready 0x122ec8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the creature's and the weapon's data blocks are read from +0x168 as struct bases, and the mode_flags sign test is written as < 0 with its arms swapped so the load stays in the branch's delay slot).
 * Whether the creature's gun may fire: its held weapon's wait is 0 or
 * less (the alternate wait when the weapon's mode_flags is negative); with no weapon, true unless it is type 0x1f.
 * The original reads both data blocks (creature.h's, weapon.h's) from actor +0x168, which is why the
 * offsets below count from there: the creature's weapon at +0x74, the weapon's mode_flags at +0x1c and
 * its wait / alt_wait at +0xc8 / +0xcc (verified: +0x168 added once, then the field). */
#include "creature.h"
#include "weapon.h"

int creature_gun_ready(Creature *creature)
{
    char *record = (char *)creature + 0x168;
    Weapon *weapon;
    char *w;
    int flags;
    float wait;

    if (!*(Weapon **)(record + 0x74) || !actor_is_weapon(*(Weapon **)(record + 0x74)))
        return creature->type != 0x1f;
    weapon = *(Weapon **)(record + 0x74);
    w = (char *)weapon + 0x168;
    flags = *(int *)(w + 0x1c);
    if (flags < 0)
        wait = *(float *)(w + 0xcc);
    else
        wait = *(float *)(w + 0xc8);
    return wait <= 0.0f;
}
