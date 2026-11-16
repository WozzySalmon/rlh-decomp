/* merge_items 0x129c50: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the three weapon
 * tables are one record from item_table's base, the taken item reuses the item variable, the loop ends with i = 3,
 * and 'return 0' is the last block (the type test wraps the body)).
 * Merges two items (verified: disassembly): finds what the other item (sender) makes with this one from the two
 * partner words; a weapon result is spawned, takes its inventory slot (or is deleted if the type is already held), is
 * attached to the controlled actor; any other result is spawned, attached and replaces this item in the inventory.
 * Both source items are removed. Returns 0 when there is no recipe. The three tables after item_table are reached as
 * offsets of it (word 40 weapon_slots, 60 ammo_reserve, 80 weapon_class_slots; verified: one lui). */
#include "item.h"
#include "player.h"
#include "merge_item.h"
#include "journal.h"

/* weapon_slots (item_table + 40 words), ammo_reserve (+60) and weapon_class_slots (+80) follow the item table: one object in the original's code (verified: the same lui, the three tables as offsets). Written as one record, as cheat_weapon_held does. */
struct ItemWeaponTables {
    Weapon *items[40];        /* item_table */
    Weapon *weapons[20];      /* weapon_slots */
    int ammo[20];             /* ammo_reserve */
    int classes[3];           /* weapon_class_slots */
};
#define TABLES ((struct ItemWeaponTables *)item_table)

int merge_items(Actor *actor, Actor *sender)
{
    MergeItemData *d = MERGE_ITEM_DATA(actor);
    int type = 0;
    Weapon *item;
    Actor *spawned;
    int index, i;
    char *wd;   /* the new item's data block (actor + 0x168): byte 228 is its inventory slot, word 9 its rounds loaded */

    if (d->partner_a == MERGE_ITEM_DATA(sender)->identity)
        type = d->result_a;
    else if (d->partner_b == MERGE_ITEM_DATA(sender)->identity)
        type = d->result_b;
    if (type != 0) {   /* the original's "return 0" is the last block: the found case falls out of this test */
        if ((unsigned int)(type - 286) < 22) {
            item = (Weapon *)item_spawn(type);
            index = item->actor.type - 287;
            wd = (char *)item + 360;
            if (TABLES->weapons[index] != 0 && TABLES->weapons[index] != item) {
                actor_send_message((Actor *)item, 0, MSG_DELETE, 0, 0);
            } else {
                ((unsigned char *)wd)[228] = inventory_weapon_count();
                item = (Weapon *)inventory_take_into_slot(item, index);
                ((int *)wd)[9] = 1;
                TABLES->ammo[index] = 4;
                i = 0;
                do {
                    if (TABLES->classes[i] == -1) {
                        TABLES->classes[i] = inventory_item_slot(item);
                        i = 3;   /* leaves the loop (the original's loop ends this way) */
                    }
                    i++;
                } while (i < 3);
            }
            item->actor.flags |= 8;
            player_weapon_attach((Player *)controlled_actor, item);
            inventory_remove((Weapon *)sender);
            actor_send_message(sender, actor, MSG_DELETE, 0, 0);
            inventory_remove((Weapon *)actor);
            actor_send_message(actor, actor, MSG_DELETE, 0, 0);
            journal_goals[0] = journal_goals[0] | 0x800000;
            return 1;
        }
        inventory_remove((Weapon *)sender);
        actor_send_message(sender, actor, MSG_DELETE, 0, 0);
        spawned = item_spawn(type);
        attach_to_actor(spawned, controlled_actor);
        spawned->flags |= 8;
        inventory_replace((Weapon *)actor, (Weapon *)spawned);
        actor_send_message(actor, actor, MSG_DELETE, 0, 0);
        return 1;
    }
    return 0;
}
