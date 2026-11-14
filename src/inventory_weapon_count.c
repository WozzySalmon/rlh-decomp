/* inventory_weapon_count 0x1b40d0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since weapon_slots is read as the weapons member of one record after item_table (one base register, the 160 in the load), as cheat_weapon_held does). The weapons held (non-empty weapon slots). The two tables are read as one record (the weapons after the 40 items), as in cheat_weapon_held: the original reaches weapon_slots from item_table's base (inferred). */
#include "inventory.h"

struct ItemAndWeaponTables {
    Weapon *items[INVENTORY_ITEM_SLOTS];
    Weapon *weapons[WEAPON_TYPE_COUNT];
};

int inventory_weapon_count(void)
{
    struct ItemAndWeaponTables *tables = (struct ItemAndWeaponTables *)item_table;
    int n = 0, i;

    for (i = 0; i < WEAPON_TYPE_COUNT; i++)
        if (tables->weapons[i])
            n++;
    return n;
}
