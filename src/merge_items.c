/* merge_items 0x129c50: UNCHECKED (match_check.py: NO MATCH, 132 words differ, ours 142 words, original 147; register allocation: the original keeps the spawned item, the table offset and the loop pointer in s0-s7 and rebuilds the table address after each call; ours allocates fewer saved registers and a different order).
 * Merges two items (verified: disassembly): finds what the other item (sender) makes with this one from the two
 * partner words; a weapon result is spawned, takes its inventory slot (or is deleted if the type is already held), is
 * attached to the controlled actor; any other result is spawned, attached and replaces this item in the inventory.
 * Both source items are removed. Returns 0 when there is no recipe. The three tables after item_table are reached as
 * offsets of it (word 40 weapon_slots, 60 ammo_reserve, 80 weapon_class_slots; verified: one lui). */
#include "item.h"
#include "player.h"
#include "merge_item.h"

/* weapon_slots (item_table + 40 words), ammo_reserve (+60) and weapon_class_slots (+80) follow the item table: one object in the original's code (verified: the same lui, the three tables as offsets) */
OWN(0x40ffc0, int journal_goals);   /* the first word of the journal goals, written gp-relative here (read by its address as journal_goals_abs) */

int merge_items(Actor *actor, Actor *sender, int message, int *data, void *reply)
{
    MergeItemData *d = MERGE_ITEM_DATA(actor);
    int type = 0;
    Weapon *item, *taken;
    Actor *spawned;
    int index, i;
    Weapon **slot;
    char *wd;   /* the new item's data block (actor + 0x168): byte 228 is its inventory slot, word 9 its rounds loaded */

    if (d->partner_a == MERGE_ITEM_DATA(sender)->identity)
        type = d->result_a;
    else if (d->partner_b == MERGE_ITEM_DATA(sender)->identity)
        type = d->result_b;
    if (type == 0)
        return 0;
    if ((unsigned int)(type - 286) < 22) {
        item = (Weapon *)item_spawn(type);
        index = item->actor.type - 287;
        slot = &item_table[index];
        wd = (char *)item + 360;
        if (slot[40] != 0 && slot[40] != item) {
            actor_send_message((Actor *)item, 0, 18, 0, 0);
        } else {
            ((unsigned char *)wd)[228] = inventory_weapon_count();
            taken = inventory_take_into_slot(item, index);
            ((int *)wd)[9] = 1;
            ((int *)slot)[60] = 4;
            for (i = 0; i < 3; i++) {
                if (((int *)item_table)[80 + i] == -1) {
                    ((int *)item_table)[80 + i] = inventory_item_slot(taken);
                    break;
                }
            }
            item = taken;
        }
        item->actor.flags |= 8;
        player_weapon_attach((Player *)controlled_actor, item);
        inventory_remove((Weapon *)sender);
        actor_send_message(sender, actor, 18, 0, 0);
        inventory_remove((Weapon *)actor);
        actor_send_message(actor, actor, 18, 0, 0);
        journal_goals = journal_goals_abs | 0x800000;
        return 1;
    }
    inventory_remove((Weapon *)sender);
    actor_send_message(sender, actor, 18, 0, 0);
    spawned = item_spawn(type);
    attach_to_actor(spawned, controlled_actor);
    spawned->flags |= 8;
    inventory_replace((Weapon *)actor, (Weapon *)spawned);
    actor_send_message(actor, actor, 18, 0, 0);
    return 1;
}
