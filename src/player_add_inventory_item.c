/* player_add_inventory_item 0x138868: the player picks up an item. A
 * weapon takes its type's slot (a second one of a held type only gives its
 * rounds to the reserve and is told message 0x12); ammo items add to the
 * reserve; the item types 0x118-0x11c get message 6; anything else goes to
 * the inventory. A kept item is flagged hidden and attached to the hand.
 * Returns the item kept (or the weapon already held), 0 if consumed. */
#include "player.h"
#include "inventory.h"
#include "item.h"

Weapon *player_add_inventory_item(Player *p, Weapon *item)
{
    Weapon *kept;

    if (actor_is_weapon(item)) {
        int idx = item->actor.type - WEAPON_FIRST_TYPE;
        Weapon *have = weapon_slots[idx];
        int i;

        if (have != 0 && have != item) {
            if ((unsigned int)(have->actor.type - 0x120) >= 2 && !(item->field_224 > 0)
                && have->actor.type != 0x126)
                ammo_reserve[idx] += item->ammo;
            actor_send_message(&item->actor, 0, MSG_DELETE, 0, 0);
            return weapon_slots[idx];
        }
        item->slot = inventory_weapon_count();
        kept = inventory_take_into_slot(item, idx);
        if (kept->actor.type == 0x120)
            ammo_reserve[idx] = item_template_find(0x120)->type;
        if (kept->actor.type == 0x121)
            ammo_reserve[idx] = item_template_find(0x121)->type;
        for (i = 0; i < 3; i++) {
            if (weapon_class_slots[i] == -1) {
                weapon_class_slots[i] = inventory_item_slot(kept);
                break;
            }
        }
    } else {
        unsigned int ammo = item->actor.type - 0x135;

        if (ammo < 0x13) {
            ammo_reserve[ammo] += item->mode_flags;
            actor_send_message(&item->actor, 0, MSG_DELETE, 0, 0);
            return 0;
        }
        if ((unsigned int)(item->actor.type - 0x118) < 5) {
            actor_send_message(&item->actor, controlled_actor, MSG_TAKE_ITEM, 0, 0);
            return 0;
        }
        kept = inventory_add_item(item);
    }
    if (kept) {
        kept->actor.flags |= WEAPON_FLAG_HIDDEN;
        player_weapon_attach(p, kept);
    }
    return kept;
}
