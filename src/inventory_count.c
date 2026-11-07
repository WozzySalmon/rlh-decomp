/* inventory_count 0x1b4080: the filled slots at the start of the item table. */
#include "inventory.h"

int inventory_count(void)
{
    int n = 0, i;

    if (item_table[0] == 0)
        return 0;
    n = 1;
    for (i = 1; i < INVENTORY_ITEM_SLOTS; i++) {
        if (item_table[i] == 0)
            break;
        n++;
    }
    return n;
}
