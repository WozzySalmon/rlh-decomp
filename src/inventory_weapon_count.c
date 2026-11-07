/* inventory_weapon_count 0x1b40d0: the weapons held (non-empty weapon slots). */
#include "inventory.h"

int inventory_weapon_count(void)
{
    int n = 0, i;

    for (i = 0; i < WEAPON_TYPE_COUNT; i++)
        if (weapon_slots[i])
            n++;
    return n;
}
