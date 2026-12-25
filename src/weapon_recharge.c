/* weapon_recharge 0x145a10: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the fields are
 * read straight off the data block pointer, the Weapon cast inline per use).
 * Adds the weapon's per-second recharge (recharge_rate) to its loaded rounds
 * one thirtieth at a time, by the update counter modulo 30, capped at capacity (verified).
 * `data` is the weapon actor + 0x168, so its +0x24 is Weapon.ammo, +0x44 capacity, +0xbc recharge_rate. */
#include "weapon.h"
#include "screen.h"

/* The fields are Weapon's, but the caller passes the data block's address. The original adds each
 * field offset straight to that pointer (ammo at +0x24), which GCC only does with the cast inline:
 * a Weapon * local makes it subtract 0x168 once and add Weapon's offsets instead. */
#define WEAPON_OF(data) DATA_OWNER(Weapon, data)

void weapon_recharge(void *data)
{
    int step = update_counter % 30;

    if (step > 0) {
        WEAPON_OF(data)->ammo += (int)((float)step * 0.033333335f * (float)WEAPON_OF(data)->recharge_rate)
                                 - (int)((float)(step - 1) * 0.033333335f * (float)WEAPON_OF(data)->recharge_rate);
    } else {
        WEAPON_OF(data)->ammo += WEAPON_OF(data)->recharge_rate
                                 - (int)((float)WEAPON_OF(data)->recharge_rate * 0.96666664f);
    }
    if (WEAPON_OF(data)->ammo > WEAPON_OF(data)->capacity)
        WEAPON_OF(data)->ammo = WEAPON_OF(data)->capacity;
}
