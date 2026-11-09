/* cheat_weapon_held 0x1acfc0: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Nonzero when the weapon slot of the given type index is filled (verified from the words: the word at
 * 0x2b8a00 + 4 * index + 160, compared with zero; that is weapon_slots[index], which sits 40 words after
 * item_table; the original reaches it from item_table's base, inferred). The two tables are written as one
 * record here, the weapons field after the 40 items, because that is how the original's code addresses them
 * (one base register, the field's 160 in the load). */
#include "inventory.h"

struct ItemAndWeaponTables {
    Weapon *items[INVENTORY_ITEM_SLOTS];
    Weapon *weapons[WEAPON_TYPE_COUNT];
};

int cheat_weapon_held(int index)
{
    struct ItemAndWeaponTables *tables = (struct ItemAndWeaponTables *)item_table;

    return tables->weapons[index] != 0;
}
