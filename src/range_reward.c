/* range_reward 0x1309b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The shooting range's reward (verified: disassembly; roles inferred from the port's note): fills range_receipt (the 6-entry
 * receipt buffer at 0x412610) with the range's item type (data +0x2c) and count (+0x30); when both are set it gives the
 * controlled actor that many of the item (item_spawn, player_add_inventory_item) and shows the receipt. */
#include "gameplay.h"
#include "container.h"
#include "inventory.h"
#include "player.h"
#include "screen.h"
#include "system.h"

void range_reward(Actor *range)
{
    char *d = (char *)range + 0x168;
    unsigned int i;
    int type;
    int count;

    memset(range_receipt, 0, sizeof(range_receipt));
    type = *(int *)(d + 0x2c);
    count = *(int *)(d + 0x30);

    range_receipt[0].type = type;
    range_receipt[0].count = count;
    if (count == 0 || type == 0)
        return;
    for (i = 0; i < *(unsigned int *)(d + 0x30); i++)
        player_add_inventory_item((Player *)controlled_actor, (Weapon *)item_spawn(*(int *)(d + 0x2c)));
    receipt_show(range_receipt, 6);
}
