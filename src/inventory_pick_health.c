/* inventory_pick_health 0x1b42b0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the two best
 * values pinned to a3/a2 (the allocator ranks them below the loop counter and table pointer), and the amount test
 * written data->amount > best_data->amount so the item's load comes first).
 * The held item of kind 0x17 (a health item) with the greatest amount (SpecialItemData.amount, +0x184), the first
 * of equals; 0 when none (verified). */
#include "item.h"
#include "actor_kind.h"
#include "player.h"

#define ITEM_DATA(a) ((SpecialItemData *)((char *)(a) + 0x168))

Actor *inventory_pick_health(void)
{
    /* The two best-so-far values are pinned: both live across the whole loop,
     * so the allocator's priority floor_log2(refs) * refs / live_length ranks
     * them below the loop counter and the table pointer (measured with -dg),
     * and the original has them in a3 and a2; declaration and expression
     * order did not move them. The pin writes no instruction. */
    register Actor *best asm("$7");
    register SpecialItemData *best_data asm("$6");
    int i;

    best = 0;
    for (i = 0; i < INVENTORY_ITEM_SLOTS; i++) {
        Actor *item = (Actor *)item_table[i];
        SpecialItemData *data;

        if (item == 0 || item->kind != KIND_HEALTH_ITEM)
            continue;
        data = ITEM_DATA(item);
        if (best == 0 || data->amount > best_data->amount) {
            best = item;
            best_data = data;
        }
    }
    return best;
}
