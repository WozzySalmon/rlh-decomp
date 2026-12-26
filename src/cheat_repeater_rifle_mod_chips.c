/* cheat_repeater_rifle_mod_chips 0x1ad140: Cheat action: if weapon slot 18 is held, raises the weapon's damage to its
 * maximum (the difference also goes to the alternate fire's damage) and its capacity to its maximum, then logs
 * "Whoopee RepeaterRifleFillModChips" (verified from the words; names inferred from weapon.h). */
#include "cheat.h"
#include "weapon.h"
#include "system.h"

void cheat_repeater_rifle_mod_chips(void)
{
    WeaponBlock *w;

    if (cheat_weapon_held(18)) {
        w = (WeaponBlock *)((char *)weapon_slots[18] + 0x168);
        w->alt_damage += w->max_damage - w->damage;
        w->damage = w->max_damage;
        w->capacity = w->max_capacity;
        debug_printf("Whoopee RepeaterRifleFillModChips\n");
    }
}
