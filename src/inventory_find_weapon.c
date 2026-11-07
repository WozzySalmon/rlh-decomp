/* inventory_find_weapon 0x1b4230: the held weapon of this template id (+0x174), 0 if none. */
#include "inventory.h"

Weapon *inventory_find_weapon(int type)
{
    int i;

    for (i = 0; i < WEAPON_TYPE_COUNT; i++) {
        Weapon *w = weapon_slots[i];

        if (w && w->kind == type)
            return w;
    }
    return 0;
}
