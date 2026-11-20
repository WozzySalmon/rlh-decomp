/* inventory_pick_health 0x1b42b0: UNCHECKED (match_check.py: NO MATCH, 17 words differ, ours 26 words, original
 * 26; the best item, the counter and the table pointer sit in other registers (a3, t0 and t1 rotated); best_data
 * now starts at 0, since cc1 warns it might be read before it is set (15 words off without that); 2026-11-20: was
 * a forced match, its two register pins dropped by the owner's rule of 2026-11-19). The forced match's notes:
 * the two best values pinned to a3/a2 (the allocator ranks them below the loop counter and table pointer), and the
 * amount test written data->amount > best_data->amount so the item's load comes first.
 * The held item of kind 0x17 (a health item) with the greatest amount (SpecialItemData.amount, +0x184), the first
 * of equals; 0 when none (verified). */
#include "item.h"
#include "actor_kind.h"
#include "player.h"

#define ITEM_DATA(a) ((SpecialItemData *)((char *)(a) + 0x168))

Actor *inventory_pick_health(void)
{
    /* The two best-so-far values live across the whole loop; the original has them in a3 and a2. */
    Actor *best;
    SpecialItemData *best_data;
    int i;

    best = 0;
    best_data = 0;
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
