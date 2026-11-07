/* inventory_serialize 0x1b4790: saves or loads the weapon table (each held
 * weapon: its index, the actor, its ammo reserve; ended by index 20), then
 * the item table (index, actor; ended by 40). Returns the bytes used. */
#include "save.h"
#include "inventory.h"

int inventory_serialize(char *buffer, int mode)
{
    char *p = buffer;
    int n = 0;

    for (n = 0; n < WEAPON_TYPE_COUNT; n++) {
        if (weapon_slots[n]) {
            p += serialize_u32(&n, p, mode);
            p += actor_serialize(&weapon_slots[n]->actor, p, mode);
            p += serialize_u32(&ammo_reserve[n], p, mode);
        }
    }
    n = WEAPON_TYPE_COUNT;
    p += serialize_u32(&n, p, mode);
    for (n = 0; n < INVENTORY_ITEM_SLOTS; n++) {
        if (item_table[n]) {
            p += serialize_u32(&n, p, mode);
            p += actor_serialize(&item_table[n]->actor, p, mode);
        }
    }
    n = INVENTORY_ITEM_SLOTS;
    p += serialize_u32(&n, p, mode);
    return p - buffer;
}
