/* inv_combine_input 0x1778c8: UNCHECKED (match_check.py: NO MATCH, 8 words differ, ours 312 words, original 312;
 * near the end the loaded pointer and the 2 swap a1 and a2, and the kind and the old index swap v1 and a0;
 * 2026-11-20: was a forced match, its two register pins dropped by the owner's rule of 2026-11-19). The forced
 * match's notes: the choice is stored through a pointer type, in
 * another alias set than the kind's int load, so the kind load carries no memory dependence on that store and the
 * item_index load is scheduled before it; the two refusal flags are this file's own gp-relative data, the pressed
 * word is read as pad_ports[0].pressed, and the block's kind and index are pinned to a0 and v1.
 * The combine page's input. Any press clears the two refusal flags. Pad bits 4 and 8 go to the map and
 * journal pages (sound 0x158); Up (0x1000) and Down (0x4000) move the items carousel's centre, skipping the first part when it is an item
 * (messages 0x27 / 0x28, slide +-1, sound 0x157; with 4 or more entries it wraps); with a choice made, 0x8000 / 0x2000 step the
 * No / Yes choice; Cross accepts on Yes, returns to the weapons (first part a weapon) or items page on No; Square makes a kind 0x1c centre
 * the second part (choice No); Triangle returns. Returns 0. Verified from the disassembly. */
#include "inventory_menu.h"
#include "actor_kind.h"
#include "gameplay.h"
#include "input.h"

OWN(0x40ff2c, int combine_limit_reached);   /* inventory_menu.h names it; gp-relative in the original, so it is this file's own */
OWN(0x40ff30, int combine_merge_failed);    /* the same */

int inv_combine_input(void)
{
    Weapon *current = inventory_item_at(inventory_menu.item_index);
    int count = inventory_count();
    int n = count;   /* the entries a move can reach */

    if (inventory_menu.part_kind[0] == KIND_MERGE_ITEM)
        n = count - 1;

    if (pad_ports[0].pressed != 0 && (combine_limit_reached != 0 || combine_merge_failed != 0)) {
        combine_limit_reached = 0;
        combine_merge_failed = 0;
    }
    if (pad_ports[0].pressed & 4) {
        MENU_VIEW()->page = MENU_PAGE_MAP;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].pressed & 8) {
        MENU_VIEW()->page = MENU_PAGE_JOURNAL;
        ui_sound_play(0x158);
    }
    if ((pad_ports[0].pressed & 0x1000) && n >= 2) {
        int next = inventory_menu.item_index + 1;

        if (!(next < count) && n >= 4)
            next = 0;
        if (next == inventory_menu.part_index[0] && inventory_menu.part_kind[0] == KIND_MERGE_ITEM)
            next++;
        if (!(next < count) && n >= 4)
            next = 0;
        if (inventory_item_at(next)) {
            if (current)
                actor_send_message(&current->actor, 0, MSG_UNHIGHLIGHT, 0, 0);
            inventory_menu.item_index = next;
            current = inventory_item_at(inventory_menu.item_index);
            if (current)
                actor_send_message(&current->actor, 0, MSG_HIGHLIGHT, 0, 0);
            inventory_menu.item_slide = 1.0f;
            ui_sound_play(0x157);
        }
    }
    if ((pad_ports[0].pressed & 0x4000) && n >= 2) {
        int next = inventory_menu.item_index - 1;

        if (next < 0 && n >= 4)
            next = count - 1;
        if (next == inventory_menu.part_index[0] && inventory_menu.part_kind[0] == KIND_MERGE_ITEM)
            next--;
        if (next < 0 && n >= 4)
            next = count - 1;
        if (inventory_item_at(next)) {
            if (current)
                actor_send_message(&current->actor, 0, MSG_UNHIGHLIGHT, 0, 0);
            inventory_menu.item_index = next;
            current = inventory_item_at(inventory_menu.item_index);
            if (current)
                actor_send_message(&current->actor, 0, MSG_HIGHLIGHT, 0, 0);
            inventory_menu.item_slide = -1.0f;
            ui_sound_play(0x157);
        }
    }
    if (MENU_VIEW()->choice >= 0) {
        if (pad_ports[0].pressed & 0x8000) {
            MENU_VIEW()->choice--;
            if (MENU_VIEW()->choice < 0)
                MENU_VIEW()->choice = 1;
            ui_sound_play(0x158);
        }
        if (pad_ports[0].pressed & 0x2000) {
            MENU_VIEW()->choice++;
            if (MENU_VIEW()->choice > 1)
                MENU_VIEW()->choice = 0;
            ui_sound_play(0x158);
        }
    }
    if (pad_ports[0].pressed & 0x40) {
        if (MENU_VIEW()->choice == 1) {
            inv_combine_accept();
        } else if (MENU_VIEW()->choice == 0) {
            if (inventory_menu.part_kind[0] == KIND_WEAPON) {
                inventory_cursor_reset();
                MENU_VIEW()->page = MENU_PAGE_WEAPONS;
            } else {
                inventory_cursor_reset();
                MENU_VIEW()->page = MENU_PAGE_ITEMS;
            }
            ui_sound_play(0x158);
        }
    }
    if (pad_ports[0].pressed & 0x80) {
        if (current->actor.kind == KIND_MERGE_ITEM) {
            MenuView *view = MENU_VIEW();
            int kind = current->actor.kind;
            unsigned short old_index = inventory_menu.item_index;

            /* The choice is written through a pointer type so this store is in another alias set than the kind
             * load above it: with both as int the kind load carries an extra memory dependence on this store, and
             * the scheduler then puts it before the item_index load (2 words off). Writes the same zero word. */
            *(void **)&view->choice = 0;
            inventory_menu.part_index[1] = old_index;
            inventory_menu.part_count = 2;
            inventory_menu.part_kind[1] = kind;
        }
        ui_sound_play(0x157);
    }
    if (pad_ports[0].pressed & 0x10) {
        if (inventory_menu.part_kind[0] == KIND_WEAPON) {
            inventory_cursor_reset();
            MENU_VIEW()->page = MENU_PAGE_WEAPONS;
        } else {
            inventory_cursor_reset();
            MENU_VIEW()->page = MENU_PAGE_ITEMS;
        }
        ui_sound_play(0x158);
    }
    return 0;
}
