/* inv_weapons_input 0x177da8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the pressed word is
 * read off the pad record (pad_ports[0].pressed) so its base is built once with 264 in the loads, the weapon's
 * kind, mode_flags, ammo, capacity and slot come off one data block at ACTOR_DATA, ammo_reserve and the class
 * slots hang off item_table's base, the reload's amount is the in-memory local initialised before the clamp,
 * part_count's store follows part_index's, each quick-slot arm assigns the slot before its sound call, the menu
 * view goes to inv_quick_slots_active through a function-pointer cast (the original's lw a0,0(v0)), and one shared
 * return keeps gcse from folding the last return to 0).
 * The weapons page's input. Without the quick-slot modifier held: Square-side bits 4 and 8 go to the map and
 * journal pages, 0x2000 to the items page (sound 0x158); Up (0x1000) and Down (0x4000) move the centre weapon
 * (messages 0x27 to the old and 0x28 to the new, slide +-1, sound 0x157; 2 or 3 weapons stop at the ends, 4 or
 * more wrap); 0x20 reloads the centre weapon from the reserve (message 0x19 with the amount, sound 0x157) unless
 * its mode_flags bit 0x4000 is set; Cross uses and equips unless the switch lock is set; 0x80 starts a combine
 * from the weapon; 0x10 closes the menu (sound 0x15a). With the modifier held, bits 0x10, 0x80 and 0x40 put the
 * weapon in quick slot 2, 1 or 0 (clearing the same weapon from the other slots). Returns what Cross used, else 0
 * (verified). */
#include "inventory_menu.h"
#include "gameplay.h"
#include "input.h"

/* The weapon's data block from +0x168, reached through a pointer to it (the
 * original builds that base once): offsets are relative to the block, the
 * Weapon offset in the comment. */
typedef struct WeaponBlock {
    char unknown_00[0x0c];       /* +0x00 Weapon's fields (include/weapon.h) +0x168 to +0x173, not used here (verified) */
    int kind;                    /* +0x0c = Weapon.kind */
    char unknown_10[0x0c];       /* +0x10 Weapon's fields (include/weapon.h) +0x178 to +0x183, not used here (verified) */
    unsigned int mode_flags;     /* +0x1c = Weapon.mode_flags */
    char unknown_20[0x04];       /* +0x20 Weapon's fields (include/weapon.h) +0x188 to +0x18b, not used here (verified) */
    int ammo;                    /* +0x24 = Weapon.ammo */
    char unknown_28[0x1c];       /* +0x28 Weapon's fields (include/weapon.h) +0x190 to +0x1ab, not used here (verified) */
    int capacity;                /* +0x44 = Weapon.capacity */
    char unknown_48[0x9c];       /* +0x48 Weapon's fields (include/weapon.h) +0x1b0 to +0x24b, not used here (verified) */
    unsigned char slot;          /* +0xe4 = Weapon.slot */
} WeaponBlock;

/* item_table and the tables after it, one record as the original reaches them (inventory.h's ItemAndWeaponTables,
 * plus the class slots at +320): one base, the offsets in the loads. */
struct WeaponTables {
    Weapon *items[INVENTORY_ITEM_SLOTS];
    Weapon *weapons[WEAPON_TYPE_COUNT];    /* weapon_slots */
    int ammo_reserve[WEAPON_TYPE_COUNT];
    int classes[3];                        /* weapon_class_slots */
};
#define TABLES ((struct WeaponTables *)item_table)

int inv_weapons_input(void)
{
    int used = 0;
    Weapon *current = inventory_weapon_by_order(inventory_menu.weapon_index);
    int weapon_count = inventory_weapon_count();
    int item_count = inventory_count();

    if (!((int (*)(void *))inv_quick_slots_active)(MENU_VIEW())) {
        if (pad_ports[0].pressed & 4) {
            MENU_VIEW()->page = MENU_PAGE_MAP;
            ui_sound_play(0x158);
        }
        if (pad_ports[0].pressed & 8) {
            MENU_VIEW()->page = MENU_PAGE_JOURNAL;
            ui_sound_play(0x158);
        }
    }
    if ((pad_ports[0].pressed & 0x1000) && weapon_count >= 2) {
        int next = inventory_menu.weapon_index + 1;

        if (!(next < weapon_count) && weapon_count >= 4)
            next = 0;
        if (inventory_weapon_by_order(next)) {
            if (current)
                actor_send_message(&current->actor, 0, MSG_UNHIGHLIGHT, 0, 0);
            inventory_set_weapon_cursor(next);
            current = inventory_weapon_by_order(inventory_menu.weapon_index);
            if (current)
                actor_send_message(&current->actor, 0, MSG_HIGHLIGHT, 0, 0);
            inventory_menu.weapon_slide = 1.0f;
            ui_sound_play(0x157);
        }
    }
    if ((pad_ports[0].pressed & 0x4000) && weapon_count >= 2) {
        int next = inventory_menu.weapon_index - 1;

        if (next < 0 && weapon_count >= 4)
            next = weapon_count - 1;
        if (inventory_weapon_by_order(next)) {
            if (current)
                actor_send_message(&current->actor, 0, MSG_UNHIGHLIGHT, 0, 0);
            inventory_set_weapon_cursor(next);
            current = inventory_weapon_by_order(inventory_menu.weapon_index);
            if (current)
                actor_send_message(&current->actor, 0, MSG_HIGHLIGHT, 0, 0);
            inventory_menu.weapon_slide = -1.0f;
            ui_sound_play(0x157);
        }
    }
    if (!((int (*)(void *))inv_quick_slots_active)(MENU_VIEW())) {
        if (pad_ports[0].pressed & 0x2000) {
            MENU_VIEW()->page = MENU_PAGE_ITEMS;
            ui_sound_play(0x158);
        }
        if (pad_ports[0].pressed & 0x20) {
            if (current != 0) {
                WeaponBlock *d = (WeaponBlock *)ACTOR_DATA(current);
                if (!(d->mode_flags & 0x4000)) {
                    int type = d->kind;
                    int index = type - 0x11f;
                    int amount = d->capacity;
                    int total = TABLES->ammo_reserve[index] + d->ammo;

                    if (total < amount && type != 0x120 && type != 0x121)
                        amount = total;
                    if (amount != 0) {
                        if (type != 0x120 && type != 0x121)
                            TABLES->ammo_reserve[index] -= amount - d->ammo;
                        actor_send_message(&current->actor, controlled_actor, MSG_SET_AMMO, (int)&amount, 0);
                    }
                }
            }
            ui_sound_play(0x157);
        }
        if (pad_ports[0].pressed & 0x40) {
            if (player_switch_lock == 0) {
                used = inventory_use_selected();
                inventory_equip_selected_weapon();
                ui_sound_play(0x157);
            }
        }
        if (pad_ports[0].pressed & 0x80) {
            if (weapon_count > 0 && item_count > 0) {
                inventory_cursor_reset();
                inventory_menu.part_kind[0] = current->actor.kind;
                inventory_menu.part_count = inventory_menu.part_count + 1;
                inventory_menu.part_index[0] = inventory_menu.weapon_index;
                MENU_VIEW()->page = MENU_PAGE_COMBINE;
            }
            ui_sound_play(0x158);
        }
        if (pad_ports[0].pressed & 0x10) {
            ingame_menu_close();
            ui_sound_play(0x15a);
        }
    } else if (current != 0) {
        WeaponBlock *d = (WeaponBlock *)ACTOR_DATA(current);
        int slot = -1;
        int i;

        if (pad_ports[0].pressed & 0x10) {
            slot = 2;
            ui_sound_play(0x157);
        }
        if (pad_ports[0].pressed & 0x80) {
            slot = 1;
            ui_sound_play(0x157);
        }
        if (pad_ports[0].pressed & 0x40) {
            slot = 0;
            ui_sound_play(0x157);
        }
        for (i = 0; i < 3; i++) {
            if (i == slot)
                TABLES->classes[i] = d->slot;
            else if (slot >= 0 && TABLES->classes[i] == d->slot)
                TABLES->classes[i] = -1;
        }
    }
    return used;
}
