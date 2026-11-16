/* inventory_count 0x1b4080: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the loop is a
 * do/while (1) whose two exit tests break, over item_table[i]: the form that gives the original's index loop, exit
 * order and instruction order).
 * The filled slots at the start of the item table. */
#include "inventory.h"

int inventory_count(void)
{
    int n = 0, i = 0;

    if (item_table[0] != 0) {
        n = 1;
        do {
            i++;
            if (i >= INVENTORY_ITEM_SLOTS)
                break;
            if (item_table[i] == 0)
                break;
            n++;
        } while (1);
    }
    return n;
}
