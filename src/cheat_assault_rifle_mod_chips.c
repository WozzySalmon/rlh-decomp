/* cheat_assault_rifle_mod_chips 0x1ad1a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Cheat action: if weapon slot 17 is held, raises the weapon's damage to its maximum (the difference also goes to the alternate fire's damage)
 * and its burst_limit to its maximum, then logs "Whoopee AssaultRifleFillModChips" (verified from the words; names inferred from weapon.h). */
#include "cheat.h"
#include "weapon.h"
#include "system.h"

/* The weapon's data block from +0x168, which this cheat reaches through a pointer to it: field offsets are relative to the block, the Weapon offset in the comment (verified). */
typedef struct WeaponBlock {
    char unknown_00[0x2c];       /* +0x00 Weapon's fields (include/weapon.h) +0x168 to +0x193, not used here (verified) */
    int damage;                  /* +0x2c = Weapon.damage */
    char unknown_30[0x14];       /* +0x30 Weapon's fields (include/weapon.h) +0x198 to +0x1ab, not used here (verified) */
    int capacity;                /* +0x44 = Weapon.capacity */
    int burst_limit;             /* +0x48 = Weapon.burst_limit */
    char unknown_4c[0x10];       /* +0x4c Weapon's fields (include/weapon.h) +0x1b4 to +0x1c3, not used here (verified) */
    int alt_damage;              /* +0x5c = Weapon.alt_damage */
    char unknown_60[0x2c];       /* +0x60 Weapon's fields (include/weapon.h) +0x1c8 to +0x1f3, not used here (verified) */
    int max_damage;              /* +0x8c = Weapon.max_damage */
    int max_capacity;            /* +0x90 = Weapon.max_capacity */
    int max_burst_limit;         /* +0x94 = Weapon.max_burst_limit */
} WeaponBlock;

void cheat_assault_rifle_mod_chips(void)
{
    WeaponBlock *w;

    if (cheat_weapon_held(17)) {
        w = (WeaponBlock *)((char *)weapon_slots[17] + 0x168);
        w->alt_damage += w->max_damage - w->damage;
        w->damage = w->max_damage;
        w->burst_limit = w->max_burst_limit;
        debug_printf("Whoopee AssaultRifleFillModChips\n");
    }
}
