/* merge_upgrade_weapon 0x129ea0: UNCHECKED (match_check.py: NO MATCH, 34 words differ, ours 73 words, original 73; the original dispatches on the model with a linear compare chain (625, then 627, then 626) and ours builds a binary decision tree from the switch, so the two differ from +0x50 to the end of the dispatch; the arms' bodies, their reply tests and the removal match).
 * A chip item upgrading a weapon (verified: disassembly): accepted when the chip's weapon type is 0x11f (any) or
 * matches the weapon's type, or when the weapon's type is one of the chip's two partner words; chips with model 625,
 * 627 and 626 send the weapon message 0x7d with modes 1, 3 and 2 and their value, and fail (0) when the weapon
 * answers 0. On success the chip is removed from the inventory and sent message 18; returns 1. */
#include "item.h"

int merge_upgrade_weapon(Actor *actor, Actor *sender, int message, int *data, void *reply)
{
    MergeItemData *d = MERGE_ITEM_DATA(actor);
    int r[3];

    if (!(d->weapon_type == 0x11f || d->partner_a == sender->type || d->partner_b == sender->type
          || d->weapon_type == sender->type))
        return 0;
    switch (actor->model) {
    case 625:
        r[0] = d->upgrade_value;
        actor_send_message(sender, actor, 125, 1, &r[0]);
        if (r[0] == 0)
            return 0;
        break;
    case 627:
        r[1] = d->upgrade_value;
        actor_send_message(sender, actor, 125, 3, &r[1]);
        if (r[1] == 0)
            return 0;
        break;
    case 626:
        r[2] = d->upgrade_value;
        actor_send_message(sender, actor, 125, 2, &r[2]);
        if (r[2] == 0)
            return 0;
        break;
    }
    inventory_remove((Weapon *)actor);
    actor_send_message(actor, actor, 18, 0, 0);
    return 1;
}
