/* inventory_weapon_by_order 0x1b4128: the held weapon whose slot (+0x24c, the
 * order it was picked up) is `order`, 0 if none. */
#include "inventory.h"

Weapon *inventory_weapon_by_order(int order)
{
    int i;

    for (i = 0; i < WEAPON_TYPE_COUNT; i++) {
        Weapon *w = weapon_slots[i];

        if (w && w->slot == order)
            return w;
    }
    return 0;
}
