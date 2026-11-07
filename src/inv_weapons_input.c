/* inv_weapons_input 0x177da8: the weapons page's input. Without the quick-slot modifier held: Square-side bits 4 and 8 go to the map and journal pages, 0x2000 to the items page (sound 0x158); Up (0x1000) and Down (0x4000) move the centre weapon (messages 0x27 to the old and 0x28 to the new, slide +-1, sound 0x157; 2 or 3 weapons stop at the ends, 4 or more wrap); 0x20 reloads the centre weapon from the reserve (message 0x19 with the amount, sound 0x157) unless its mode_flags bit 0x4000 is set; Cross uses and equips unless the switch lock is set; 0x80 starts a combine from the weapon; 0x10 closes the menu (sound 0x15a). With the modifier held, bits 0x10, 0x80 and 0x40 put the weapon in quick slot 2, 1 or 0 (clearing the same weapon from the other slots). Returns what Cross used, else 0 (verified). */
#include "inventory_menu.h"
#include "gameplay.h"

int inv_weapons_input(void)
{
    int used = 0;
    Weapon *current = inventory_weapon_by_order(inventory_menu.weapon_index);
    int weapon_count = inventory_weapon_count();
    int item_count = inventory_count();

    MENU_VIEW();
    if (!inv_quick_slots_active()) {
        if (pad_pressed & 4) {
            MENU_VIEW()->page = MENU_PAGE_MAP;
            ui_sound_play(0x158);
        }
        if (pad_pressed & 8) {
            MENU_VIEW()->page = MENU_PAGE_JOURNAL;
            ui_sound_play(0x158);
        }
    }
    if ((pad_pressed & 0x1000) && weapon_count >= 2) {
        int next = inventory_menu.weapon_index + 1;

        if (!(next < weapon_count) && weapon_count >= 4)
            next = 0;
        if (inventory_weapon_by_order(next)) {
            if (current)
                actor_send_message(&current->actor, 0, 0x27, 0, 0);
            inventory_set_weapon_cursor(next);
            current = inventory_weapon_by_order(inventory_menu.weapon_index);
            if (current)
                actor_send_message(&current->actor, 0, 0x28, 0, 0);
            inventory_menu.weapon_slide = 1.0f;
            ui_sound_play(0x157);
        }
    }
    if ((pad_pressed & 0x4000) && weapon_count >= 2) {
        int next = inventory_menu.weapon_index - 1;

        if (next < 0 && weapon_count >= 4)
            next = weapon_count - 1;
        if (inventory_weapon_by_order(next)) {
            if (current)
                actor_send_message(&current->actor, 0, 0x27, 0, 0);
            inventory_set_weapon_cursor(next);
            current = inventory_weapon_by_order(inventory_menu.weapon_index);
            if (current)
                actor_send_message(&current->actor, 0, 0x28, 0, 0);
            inventory_menu.weapon_slide = -1.0f;
            ui_sound_play(0x157);
        }
    }
    MENU_VIEW();
    if (!inv_quick_slots_active()) {
        if (pad_pressed & 0x2000) {
            MENU_VIEW()->page = MENU_PAGE_ITEMS;
            ui_sound_play(0x158);
        }
        if (pad_pressed & 0x20) {
            if (current != 0 && !(current->mode_flags & 0x4000)) {
                int type = current->kind;
                int want = current->capacity;
                int total = ammo_reserve[type - 0x11f] + current->ammo;

                if (total < want && type != 0x120 && type != 0x121)
                    want = total;
                if (want != 0) {
                    int amount = want;

                    if (type != 0x120 && type != 0x121)
                        ammo_reserve[type - 0x11f] -= want - current->ammo;
                    actor_send_message(&current->actor, controlled_actor, 0x19, (int)&amount, 0);
                }
            }
            ui_sound_play(0x157);
        }
        if (pad_pressed & 0x40) {
            if (player_switch_lock == 0) {
                used = inventory_use_selected();
                inventory_equip_selected_weapon();
                ui_sound_play(0x157);
            }
        }
        if (pad_pressed & 0x80) {
            if (weapon_count > 0 && item_count > 0) {
                short old_index;

                inventory_cursor_reset();
                old_index = inventory_menu.weapon_index;
                inventory_menu.part_kind[0] = current->actor.kind;
                inventory_menu.part_index[0] = old_index;
                inventory_menu.part_count = inventory_menu.part_count + 1;
                MENU_VIEW()->page = MENU_PAGE_COMBINE;
            }
            ui_sound_play(0x158);
        }
        if (pad_pressed & 0x10) {
            ingame_menu_close();
            ui_sound_play(0x15a);
        }
        return used;
    }
    if (current != 0) {
        int slot = -1;
        int i;

        if (pad_pressed & 0x10) {
            ui_sound_play(0x157);
            slot = 2;
        }
        if (pad_pressed & 0x80) {
            ui_sound_play(0x157);
            slot = 1;
        }
        if (pad_pressed & 0x40) {
            slot = 0;
            ui_sound_play(0x157);
        }
        for (i = 0; i < 3; i++) {
            if (i == slot)
                weapon_class_slots[i] = current->slot;
            else if (slot >= 0 && weapon_class_slots[i] == current->slot)
                weapon_class_slots[i] = -1;
        }
    }
    return used;
}
