/* inventory_weapon_by_order 0x1b4128: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the
 * weapon slots are read as the weapons member of one record after item_table (one base register, the 160 added
 * once), as inventory_weapon_count does (decomp-permuter)).
 * The held weapon whose slot (+0x24c, the
 * order it was picked up) is `order`, 0 if none. The weapons are read as the weapons member of one record after
 * item_table (one base register, the 160 in the add; inferred from the original's words), as in
 * inventory_weapon_count. */
#include "inventory.h"

Weapon *inventory_weapon_by_order(int order)
{
    struct ItemAndWeaponTables *tables = (struct ItemAndWeaponTables *)item_table;
    int i;

    for (i = 0; i < WEAPON_TYPE_COUNT; i++) {
        Weapon *w = tables->weapons[i];

        if (w && w->slot == order)
            return w;
    }
    return 0;
}
