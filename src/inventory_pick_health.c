/* inventory_pick_health 0x1b42b0: UNCHECKED (match_check.py: NO MATCH, 9 words differ, ours 26 words, original
 * 26; the two best-so-far values sit in a2/a3 where the original has a3/a2).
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
        if (best == 0) {
            best = item;
            best_data = data;
        } else if (data->amount > best_data->amount) {
            best = item;
            best_data = data;
        }
    }
    return best;
}
