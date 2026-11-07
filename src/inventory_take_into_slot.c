/* inventory_take_into_slot 0x1b3b98: takes the item (inventory_take) and puts the result in weapon_slots[slot]; returns it (verified). */
#include "inventory.h"

Weapon *inventory_take_into_slot(Weapon *item, int slot)
{
    Weapon *taken = inventory_take(item);

    weapon_slots[slot] = taken;
    return taken;
}
