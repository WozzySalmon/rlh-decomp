/* cheat_rifle_mod_chips 0x1ad020: Cheat action: if weapon slot 1 is held, raises the weapon's damage to its maximum
 * (the difference also goes to the alternate fire's damage) and its burst_limit to its maximum, then logs "Whoopee
 * RifleFillModChips" (verified from the words; names inferred from weapon.h). */
#include "cheat.h"
#include "weapon.h"
#include "system.h"

void cheat_rifle_mod_chips(void)
{
    WeaponBlock *w;

    if (cheat_weapon_held(1)) {
        w = (WeaponBlock *)((char *)weapon_slots[1] + 0x168);
        w->alt_damage += w->max_damage - w->damage;
        w->damage = w->max_damage;
        w->burst_limit = w->max_burst_limit;
        debug_printf("Whoopee RifleFillModChips\n");
    }
}
