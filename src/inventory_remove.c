/* inventory_remove 0x1b3c80: byte for byte the original's (match_check.py: MATCH, 2026-11-13, the weapon tables
 * are word offsets of the item table's block (as inventory_clear), the record base at +0x168 is declared in the
 * loop body so the original hoists it into a0, order is an int, the two weapon loops use separate counters, and n
 * is the index of the last held item).
 * Removes an item. A weapon (types 0x11e-0x133)
 * is freed and its slot and ammo reserve cleared, the later weapons' orders
 * and the class slots closing up. Another item is refused while its stack
 * count is nonzero; else the later slots move down one.
 * The original reaches the weapon's own record (its data block at +0x168)
 * through one base, and the three weapon tables as word offsets of the item
 * table's block (40 weapon slots, then 20 ammo reserves at word 60, then the
 * 3 class slots at word 80; verified: one `lui` and the offsets 160, 240 and
 * 320), so they are written that way here (as inventory_clear does). The
 * record may be declared in the loop body: the original hoists the base out
 * of the loop and keeps it in a0. */
#include "inventory.h"
#include "system.h"


void inventory_remove(Weapon *item)
{
    int class_slots = 80;                 /* the weapon-class slots' first word of the item table's base */
    int i, j, k;

    if ((unsigned int)(item->actor.type - 0x11e) < 0x16) {
        for (i = 0; i < WEAPON_TYPE_COUNT; i++) {
            if (item_table[40 + i] == item) {
                char *data = (char *)&item->model;    /* +0x168: the weapon's own record */
                int order = *(unsigned char *)(data + 0xe4);   /* +0x24c slot, signed for the compares below */

                for (j = 0; j < 3; j++) {
                    if (((int *)item_table)[class_slots + j] == inventory_item_slot(item))
                        ((int *)item_table)[class_slots + j] = -1;
                    if (order < ((int *)item_table)[class_slots + j])
                        ((int *)item_table)[class_slots + j]--;
                }
                for (k = 0; k < WEAPON_TYPE_COUNT; k++) {
                    Weapon *w = item_table[40 + k];

                    if (w != 0) {
                        char *wd = (char *)&w->model;

                        if (order < *(unsigned char *)(wd + 0xe4))
                            *(unsigned char *)(wd + 0xe4) -= 1;
                    }
                }
                actor_free(&item->actor);
                item_table[40 + i] = 0;                   /* the weapon slot */
                *(int *)&item_table[60 + i] = 0;          /* its ammo reserve */
                return;
            }
        }
    } else {
        for (i = 0; i < INVENTORY_ITEM_SLOTS; i++) {
            char *data = (char *)&item->model;    /* +0x168: the item's own record */

            if (item_table[i] != item)
                continue;
            {
                int n;                                /* the index of the last held item */
                Weapon **last;

                if (*(int *)(data + 0x14) != 0)       /* +0x17c the stack count */
                    return;
                memcpy(&item_table[i], &item_table[i + 1], (INVENTORY_ITEM_SLOTS - 1 - i) * 4);
                item_table[INVENTORY_ITEM_SLOTS - 1] = 0;
                n = inventory_count() - 1;
                if (n < 0)
                    return;
                last = &item_table[n];
                if (*last == 0)
                    return;
                if ((*last)->actor.kind != 0) {
                    if (n < 1)
                        return;
                    if ((*last)->actor.type != item_table[n - 1]->actor.type)
                        return;
                }
                *last = 0;
                return;
            }
        }
    }
}
