/* health_item_message 0x126bd0: message 0x20 (use) sends the player 0x21 with the item's amount
 * (inferred: heal); 0x22 sends the item message 0x12 (consume one); 0x23 acts as 0x20; the rest is
 * the shared item_message. Returns 1 for 0x20, 0x22 and 0x23. */
#include "item.h"

int health_item_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    if (message == 0x20) {
        actor_send_message(controlled_actor, actor, 0x21, (int)((Weapon *)actor)->mode_flags, 0);
        return 1;
    }
    if (message == 0x22) {
        actor_send_message(actor, 0, 0x12, 0, 0);
        return 1;
    }
    if (message == 0x23)
        message = 0x20;
    return item_message(actor, sender, message, data, reply);
}
