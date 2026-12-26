/* cheat_bolt_thrower_mod_chips 0x1ad200: Cheat action: if weapon slot 12 is held, raises the weapon's damage to its
 * maximum (the difference also goes to the alternate fire's damage), then logs "Whoopee BoltThrowerFillModChips"
 * (verified from the words; names inferred from weapon.h). */
#include "cheat.h"
#include "weapon.h"
#include "system.h"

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
