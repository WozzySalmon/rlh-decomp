/* item_use 0x127068: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the type test is
 * nested ifs (type < 0x7b, then type >= 0x79 returns) rather than one range test, and the line choice is written
 * rand_int_range(0,100) <= 49 ? 0x49d : 0x49e, whose slt-with-49-in-a-register form is the original's).
 * Using an item. A copy of it is offered (message 6) to every droid (type 12)
 * within 2.0 of the player; if one takes it (the reply is set) the item leaves the inventory and
 * loses one (message 0x12) and it returns 1. Otherwise the copy is deleted and the world's
 * "use item here" triggers are tried; with none (and the item not of type 0x79/0x7a) Nick says
 * line 0x49d or 0x49e. Returns 0 unless the droid took it or a trigger fired. */
#include "item.h"
#include "rand.h"

int item_use(Actor *item)
{
    int reply = 0;
    Actor *copy = actor_spawn_item_at(item);

    if (actor_send_to_nearby(controlled_actor, 6, (int)copy, 12, &reply, 2.0f) && reply) {
        inventory_remove((Weapon *)item);
        actor_send_message(item, 0, MSG_DELETE, 0, 0);
        return 1;
    }
    actor_delete(copy);
    if (item_use_on_world(item))
        return 1;
    if (item->type < 0x7b) {
        if (item->type >= 0x79)
            return 0;
    }
    voice_over_play(rand_int_range(0, 100) <= 49 ? 0x49d : 0x49e, 0, 0);
    return 0;
}
