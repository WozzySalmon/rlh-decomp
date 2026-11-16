/* merge_item_message 0x129fc8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, adopted).
 * Message 0x25 asks the item to merge: a
 * weapon sender (kind 0xc) gets its upgrade, any other sender the merge of
 * items; the answer goes into *data and the message is handled. Everything
 * else is the plain item's. */
#include "item.h"
#include "actor_kind.h"

int merge_item_message(Actor *actor, Actor *sender, int message, int *data, void *reply)
{
    if (message == 0x25) {
        if (sender->kind == KIND_WEAPON)
            *data = merge_upgrade_weapon(actor, sender);
        else
            *data = merge_items(actor, sender);
        return 1;
    }
    return item_message(actor, sender, message, (int)data, reply);
}
