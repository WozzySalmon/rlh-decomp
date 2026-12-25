/* inventory_take 0x1b3b20: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Takes a world item into the inventory: unless it
 * already is an inventory object (actor +0x2c is -1; inferred) a copy is made
 * and the original is told message 0x12; the result is flagged held
 * (flags bit 27; inferred). */
#include "inventory.h"
#include "gameplay.h"
#include "actor.h"


Weapon *inventory_take(Weapon *item)
{
    if (item->actor.decl_index != -1) {
        Weapon *copy = (Weapon *)actor_spawn_item_at(&item->actor);
        actor_send_message(&item->actor, 0, MSG_DELETE, 0, 0);
        item = copy;
    }
    item->actor.flags |= 0x8000000;
    return item;
}
