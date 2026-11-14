/* inventory_take_into_slot 0x1b3b98: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since weapon_slots is reached from item_table's base (a local record of the 40 items then the weapons, as cheat_weapon_held does)).
 * Takes the item (inventory_take) and puts the result in weapon_slots[slot]; returns it (verified).
 * The original reaches weapon_slots from item_table's base (0x2b8a00, the weapons 40 words after the items), as
 * cheat_weapon_held does (inferred from the words). */
#include "inventory.h"

struct ItemAndWeaponTables {
    Weapon *items[INVENTORY_ITEM_SLOTS];
    Weapon *weapons[WEAPON_TYPE_COUNT];
};

Weapon *inventory_take_into_slot(Weapon *item, int slot)
{
    Weapon *taken = inventory_take(item);

    ((struct ItemAndWeaponTables *)item_table)->weapons[slot] = taken;
    return taken;
}
