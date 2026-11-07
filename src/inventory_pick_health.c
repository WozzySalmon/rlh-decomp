/* inventory_pick_health 0x1b42b0: the held item of kind 0x17 (a health item) with the greatest amount (SpecialItemData.amount, +0x184), the first of equals; 0 when none (verified). */
#include "item.h"
#include "player.h"

#define ITEM_AMOUNT(a) (((SpecialItemData *)((char *)(a) + 0x168))->amount)

Actor *inventory_pick_health(void)
{
    Actor *best = 0;
    int i;

    for (i = 0; i < INVENTORY_ITEM_SLOTS; i++) {
        Actor *item = (Actor *)item_table[i];

        if (item == 0 || item->kind != 0x17)
            continue;
        if (best == 0 || ITEM_AMOUNT(best) < ITEM_AMOUNT(item))
            best = item;
    }
    return best;
}
