/* inventory_free_all 0x1b3a58: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the -1 is
 * held in a local before the class-slot loop and the loop's index is written classes[i = n]).
 * Frees every actor in the item table (40) and the weapon table (20), clears both
 * tables and the parallel ammo reserve, and resets the three weapon-class slots to -1 (inferred: function-notes;
 * counts and tables verified from the words). The original reaches all of them off item_table's base (they are one
 * block there: item_table[40..59] = weapon_slots, [60..79] = ammo_reserve, [80..82] = weapon_class_slots), so
 * they are indexed from item_table here; the class slots' loop indexes that block as a record, which is what makes
 * the original add their whole 328 to the base in one instruction. */
#include "inventory.h"

/* item_table and the weapon, ammo and class tables after it as the one record the original addresses (the layout
 * cheat_weapon_held.c declares for the first two fields; the other two are verified from the offsets 240 and 320
 * this function's words use). */
struct InventoryTables {
    Weapon *items[INVENTORY_ITEM_SLOTS];
    Weapon *weapons[WEAPON_TYPE_COUNT];
    int ammo[WEAPON_TYPE_COUNT];
    int classes[3];
};

void inventory_free_all(void)
{
    int i;
    int none;
    int n;

    for (i = 0; i < 40; i++) {
        if (item_table[i])
            actor_free(&item_table[i]->actor);
        item_table[i] = 0;
    }
    for (i = 0; i < 20; i++) {
        if (item_table[40 + i])
            actor_free(&item_table[40 + i]->actor);
        item_table[40 + i] = 0;
        ((int *)item_table)[60 + i] = 0;
    }
    /* nudge: the -1 is held in a local before the loop, and the loop counter is also copied to i in the index (a
       dead store: i is not read again); both only steer the order of the original's constants and counter */
    none = -1;
    for (n = 2; n >= 0; n--)
        ((struct InventoryTables *)item_table)->classes[i = n] = none;
}
