/* health_item_message 0x126bd0: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the amount
 * is read off the item's +0x168 data block base and the 0x23 test is a branch, not the conditional move the two
 * plain stores had made of it).
 * Message 0x20 (use) sends the player 0x21 with the item's amount
 * (inferred: heal); 0x22 sends the item message 0x12 (consume one); 0x23 acts as 0x20; the rest is
 * the shared item_message. Returns 1 for 0x20, 0x22 and 0x23. */
#include "item.h"

int health_item_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    /* The amount is the item's own data block field (actor +0x184), which the original reads off the
       +0x168 base it builds once (addiu v1,actor,360; lw a3,28(v1)), as it does for every kind's data. */
    SpecialItemData *item = (SpecialItemData *)ACTOR_DATA(actor);
    int used;

    if (message == 0x20) {
        actor_send_message(controlled_actor, actor, 0x21, item->amount, 0);
        return 1;
    }
    if (message == 0x22) {
        actor_send_message(actor, 0, 0x12, 0, 0);
        return 1;
    }
    /* nudge: the store back into `message` is dead; it keeps GCC from if-converting the 0x23 test into
       movz/movn (the original branches, with the 0x20 in the branch's delay slot) */
    used = message;
    if (used == 0x23)
        message = used = 0x20;
    return item_message(actor, sender, used, data, reply);
}
