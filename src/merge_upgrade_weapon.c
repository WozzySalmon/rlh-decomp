/* merge_upgrade_weapon 0x129ea0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since an if/else
 * chain gave the original's linear model dispatch, an empty memory asm in the last arm kept the three reply tests
 * apart, and two v0 pins picked the reply registers).
 * A chip item upgrading a weapon (verified: disassembly): accepted when the chip's weapon type is 0x11f (any) or
 * matches the weapon's type, or when the weapon's type is one of the chip's two partner words; chips with model 625,
 * 627 and 626 send the weapon message 0x7d with modes 1, 3 and 2 and their value, and fail (0) when the weapon
 * answers 0. On success the chip is removed from the inventory and sent message 18; returns 1. */
#include "item.h"

int merge_upgrade_weapon(Actor *actor, Actor *sender)
{
    MergeItemData *d = MERGE_ITEM_DATA(actor);
    int r[3];

    if (!(d->weapon_type == 0x11f || d->partner_a == sender->type || d->partner_b == sender->type
          || d->weapon_type == sender->type))
        goto fail_early;
    if (actor->model == 625) {
        register int a0 asm("$2"); /* nudge: the original reads the first reply into v0 */
        r[0] = d->upgrade_value;
        actor_send_message(sender, actor, 125, 1, &r[0]);
        a0 = r[0];
        if (a0 != 0)
            goto remove;
        goto fail_late;
    } else if (actor->model == 627) {
        register int a1 asm("$2"); /* nudge: the original reads the second reply into v0 */
        r[1] = d->upgrade_value;
        actor_send_message(sender, actor, 125, 3, &r[1]);
        a1 = r[1];
        if (a1 != 0)
            goto remove;
        goto fail_late;
    } else if (actor->model == 626) {
        r[2] = d->upgrade_value;
        actor_send_message(sender, actor, 125, 2, &r[2]);
        asm volatile("" ::: "memory"); /* nudge: keeps this reply test out of the shared one */
        if (r[2] == 0)
            goto fail_early;
    }
remove:
    inventory_remove((Weapon *)actor);
    actor_send_message(actor, actor, MSG_DELETE, 0, 0);
    return 1;
fail_late:
    return 0;
fail_early:
    return 0;
}
