/* player_cycle_weapon 0x138600: switches the held weapon. With `type` it
 * searches the slots from that type onwards (stepping back or forward by
 * `backwards`); with 0 it steps to the next weapon class that has a weapon.
 * Holsters the old one (hidden flag), takes the new one, returns 1 if it
 * changed. */
#include "inventory_menu.h"
#include "player.h"

int player_cycle_weapon(Player *p, int backwards, int type)
{
    Weapon *held = p->weapon;
    int cur = -1;
    int idx = 0;
    int slot = 0;       /* index into weapon_slots */
    int start;
    Weapon *nw;
    Weapon *old;

    if (!actor_is_weapon(held))
        held = 0;
    if (type) {
        slot = type - WEAPON_FIRST_TYPE;
    } else if (held) {
        int i;
        slot = p->weapon_type - WEAPON_FIRST_TYPE;
        for (i = 0; i < 3; i++) {
            if (held->slot == weapon_class_slots[i]) {
                cur = i;
                idx = backwards ? i - 1 : i + 1;
                if (idx < 0)
                    idx = 2;
                else if (idx > 2)
                    idx = 0;
                break;
            }
        }
    }
    if ((unsigned int)slot >= WEAPON_TYPE_COUNT)
        slot = 0;
    start = slot;

    if (type == 0) {
        int n;
        for (n = 0; n < 3; ) {
            if (weapon_class_slots[idx] >= 0 && idx != cur) {
                int j;
                for (j = 0; j < WEAPON_TYPE_COUNT; j++) {
                    Weapon *w = weapon_slots[j];
                    if (w && w->slot == weapon_class_slots[idx]) {
                        slot = j;
                        break;
                    }
                }
                break;
            }
            idx += backwards ? -1 : 1;
            if (idx < 0)
                idx = 2;
            else if (idx > 2)
                idx = 0;
            n++;
        }
        if (weapon_slots[slot] == 0 || weapon_slots[slot] == held)
            return 0;
    } else {
        for (;;) {
            Weapon *w = weapon_slots[slot];
            if (w != 0 && w != held)
                break;
            slot += backwards ? -1 : 1;
            if (slot < 0)
                slot = WEAPON_TYPE_COUNT - 1;
            else if (slot > WEAPON_TYPE_COUNT - 1)
                slot = 0;
            if (slot == start)
                return 0;
        }
    }

    old = p->weapon;
    if (old)
        old->actor.flags |= WEAPON_FLAG_HIDDEN;
    nw = weapon_slots[slot];
    inventory_set_weapon_cursor(nw->slot);
    p->weapon = nw;
    p->weapon_type = nw->actor.type;
    return 1;
}
