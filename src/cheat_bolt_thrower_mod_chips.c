/* cheat_bolt_thrower_mod_chips 0x1ad200: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Cheat action: if weapon slot 12 is held, raises the weapon's damage to its maximum (the difference also goes to the alternate fire's damage),
 * then logs "Whoopee BoltThrowerFillModChips" (verified from the words; names inferred from weapon.h). */
#include "cheat.h"
#include "weapon.h"
#include "system.h"

/* The weapon's data block from +0x168, which this cheat reaches through a pointer to it: field offsets are relative to the block, the Weapon offset in the comment (verified). */
typedef struct WeaponBlock {
    char unknown_00[0x2c];       /* +0x00 Weapon's fields (include/weapon.h) +0x168 to +0x193, not used here (verified) */
    int damage;                  /* +0x2c = Weapon.damage */
    char unknown_30[0x2c];       /* +0x30 Weapon's fields (include/weapon.h) +0x198 to +0x1c3, not used here (verified) */
    int alt_damage;              /* +0x5c = Weapon.alt_damage */
    char unknown_60[0x2c];       /* +0x60 Weapon's fields (include/weapon.h) +0x1c8 to +0x1f3, not used here (verified) */
    int max_damage;              /* +0x8c = Weapon.max_damage */
} WeaponBlock;

void cheat_bolt_thrower_mod_chips(void)
{
    WeaponBlock *w;

    if (cheat_weapon_held(12)) {
        w = (WeaponBlock *)((char *)weapon_slots[12] + 0x168);
        w->alt_damage += w->max_damage - w->damage;
        w->damage = w->max_damage;
        debug_printf("Whoopee BoltThrowerFillModChips\n");
    }
}
