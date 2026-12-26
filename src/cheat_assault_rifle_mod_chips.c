/* cheat_assault_rifle_mod_chips 0x1ad1a0: Cheat action: if weapon slot 17 is held, raises the weapon's damage to its
 * maximum (the difference also goes to the alternate fire's damage) and its burst_limit to its maximum, then logs
 * "Whoopee AssaultRifleFillModChips" (verified from the words; names inferred from weapon.h). */
#include "cheat.h"
#include "weapon.h"
#include "system.h"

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
