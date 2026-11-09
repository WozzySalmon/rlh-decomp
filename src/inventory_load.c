/* inventory_load 0x1b4928: byte for byte the original's (match_check.py: MATCH, 2026-11-08). */
/* inventory_load 0x1b4928: restores the inventory from a save buffer. Reads the weapon table: an index, then (below
 * 20) that weapon (inventory_load_item) and its ammo reserve, until an index of 20 ends it; then the item table the
 * same way, ended by 40. Returns the bytes read (inferred: function-notes; the flow verified from the words). `ammo_reserve` is reached as weapon_slots + 20 words
 * (the original takes both off one base). */
#include "save.h"
#include "inventory.h"

int inventory_load(char *buffer, int mode)
{
    char *start = buffer;
    unsigned int n = 0;

    do {
        buffer += serialize_u32(&n, buffer, mode);
        if (n < WEAPON_TYPE_COUNT) {
            buffer += inventory_load_item(&weapon_slots[n], buffer, mode);
            buffer += serialize_u32((int *)weapon_slots + WEAPON_TYPE_COUNT + n, buffer, mode);
        }
    } while (n < WEAPON_TYPE_COUNT);
    n = 0;
    do {
        buffer += serialize_u32(&n, buffer, mode);
        if (n < INVENTORY_ITEM_SLOTS)
            buffer += inventory_load_item(&item_table[n], buffer, mode);
    } while (n < INVENTORY_ITEM_SLOTS);
    return buffer - start;
}
