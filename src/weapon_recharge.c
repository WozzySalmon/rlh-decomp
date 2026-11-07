/* weapon_recharge 0x145a10: adds the weapon's per-second recharge (field_224) to its loaded rounds
 * one thirtieth at a time, by the update counter modulo 30, capped at capacity (verified).
 * `data` is the weapon actor + 0x168, so its +0x24 is Weapon.ammo, +0x44 capacity, +0xbc field_224. */
#include "weapon.h"
#include "screen.h"

void weapon_recharge(void *data)
{
    Weapon *weapon = (Weapon *)((char *)data - 0x168);
    int step = update_counter % 30;

    if (step > 0) {
        weapon->ammo += (int)((float)step * 0.033333335f * (float)weapon->field_224)
                        - (int)((float)(step - 1) * 0.033333335f * (float)weapon->field_224);
    } else {
        weapon->ammo += weapon->field_224 - (int)((float)weapon->field_224 * 0.96666664f);
    }
    if (weapon->ammo > weapon->capacity)
        weapon->ammo = weapon->capacity;
}
