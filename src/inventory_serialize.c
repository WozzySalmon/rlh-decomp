/* inventory_serialize 0x1b4790: byte for byte the original's (match_check.py: MATCH, 2026-11-13, the three tables
 * are one record cast afresh at each access (the second loop's base then comes from the kept high half), n is
 * unsigned, and a second copy of the buffer pointer (start) is made from p).
 * Saves or loads the weapon table (each held
 * weapon: its index, the actor, its ammo reserve; ended by index 20), then
 * the item table (index, actor; ended by 40). Returns the bytes used. */
#include "save.h"
#include "inventory.h"

/* item_table and the weapon table and ammo reserve after it as the one record the original addresses (the layout
 * inventory_free_all.c declares; the offsets 160 and 240 are in this function's words). Each access casts
 * item_table afresh: a pointer variable would keep one base register for both loops, and the original rebuilds
 * the second loop's base from the kept high half (inferred from match_check). `start` is a second copy of the
 * buffer (the original copies p to it). */
struct InventoryTables {
    Weapon *items[INVENTORY_ITEM_SLOTS];
    Weapon *weapons[WEAPON_TYPE_COUNT];
    int ammo[WEAPON_TYPE_COUNT];
};

int inventory_serialize(char *buffer, int mode)
{
    char *p = buffer;
    char *start = p;
    unsigned int n = 0;

    for (n = 0; n < WEAPON_TYPE_COUNT; n++) {
        if (((struct InventoryTables *)item_table)->weapons[n]) {
            p += serialize_u32(&n, p, mode);
            p += actor_serialize(&((struct InventoryTables *)item_table)->weapons[n]->actor, p, mode);
            p += serialize_u32(&((struct InventoryTables *)item_table)->ammo[n], p, mode);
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
    return p - start;
}
