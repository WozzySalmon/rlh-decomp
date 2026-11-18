/* player_add_inventory_item 0x138868: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the
 * reserve word is written through a pointer-typed lvalue (the original's alias set: its next item->actor.type load
 * stays above the store) and the class slots are a struct member, whose +0x140 the original builds in a second
 * addiu).
 * The player picks up an item. A
 * weapon takes its type's slot (a second one of a held type only gives its
 * rounds to the reserve and is told message 0x12); ammo items add to the
 * reserve; the item types 0x118-0x11c get message 6; anything else goes to
 * the inventory. A kept item is flagged hidden and attached to the hand.
 * Returns the item kept (or the weapon already held), 0 if consumed. */
#include "player.h"
#include "inventory.h"
#include "item.h"

/* The item table from its reserve words on (inventory.h's ItemAndWeaponTables
 * stops after ammo_reserve). The member types are the ones the original writes
 * its words with: the reserve word as a pointer (that alias set is what leaves
 * the next item->actor.type load above the store) and the class slots as a
 * member, whose +0x140 the original builds in a second addiu. Both verified
 * against the original's words. */
struct ItemTableTail {
    char before_reserve[0xf0];            /* the item slots and the weapon slots */
    void *reserve[WEAPON_TYPE_COUNT];     /* +0xf0 the ammo_reserve words */
    int class_slot[3];                    /* +0x140 weapon_class_slots: -1 when free */
};

Weapon *player_add_inventory_item(Player *p, Weapon *item)
{

    if (actor_is_weapon(item)) {
        int idx = item->actor.type - WEAPON_FIRST_TYPE;
        Weapon *have = ((struct ItemAndWeaponTables *)item_table)->weapons[idx];
        char *d = ACTOR_DATA(item);
        int i;

        if (have != 0 && have != item) {
            if ((unsigned int)(have->actor.type - 0x120) >= 2 && !(*(int *)(d + 188) > 0)
                && have->actor.type != 0x126)
                ((struct ItemAndWeaponTables *)item_table)->ammo_reserve[idx] += *(int *)(d + 36);
            actor_send_message(&item->actor, 0, MSG_DELETE, 0, 0);
            return ((struct ItemAndWeaponTables *)item_table)->weapons[idx];
        }
        *(unsigned char *)(d + 228) = inventory_weapon_count();
        item = inventory_take_into_slot(item, idx);
        if (item->actor.type == 0x120)
            ((struct ItemTableTail *)item_table)->reserve[idx] = (void *)item_template_find(0x120)->type;
        if (item->actor.type == 0x121)
            ((struct ItemAndWeaponTables *)item_table)->ammo_reserve[idx] = item_template_find(0x121)->type;
        for (i = 0; i < 3; i++) {
            if (((struct ItemTableTail *)item_table)->class_slot[i] == -1) {
                ((struct ItemTableTail *)item_table)->class_slot[i] = inventory_item_slot(item);
                i = 3;
            }
        }
    } else {
        unsigned int ammo = item->actor.type - 0x135;

        if (ammo < 0x13) {
            ((struct ItemAndWeaponTables *)item_table)->ammo_reserve[ammo] += item->mode_flags;
            actor_send_message(&item->actor, 0, MSG_DELETE, 0, 0);
            return 0;
        }
        if ((unsigned int)(item->actor.type - 0x118) < 5) {
            actor_send_message(&item->actor, controlled_actor, MSG_TAKE_ITEM, 0, 0);
            return 0;
        }
        item = inventory_add_item(item);
    }
    if (item) {
        item->actor.flags |= WEAPON_FLAG_HIDDEN;
        player_weapon_attach(p, item);
    }
    return item;
}
