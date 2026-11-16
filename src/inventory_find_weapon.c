/* inventory_find_weapon 0x1b4230: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the
 * weapon
 * table is indexed as item_table's field 40, so the original's one base and its 160-byte addiu come out, as in
 * cheat_weapon_held). The held weapon of this template id (+0x174), 0 if none. */
#include "inventory.h"

Weapon *inventory_find_weapon(int type)
{
    struct ItemAndWeaponTables *tables = (struct ItemAndWeaponTables *)item_table;
    int i;

    for (i = 0; i < WEAPON_TYPE_COUNT; i++) {
        Weapon *w = tables->weapons[i];

        if (w && w->kind == type)
            return w;
    }
    return 0;
}
