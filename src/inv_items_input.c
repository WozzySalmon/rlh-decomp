/* inv_items_input 0x177590: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the pressed
 * word is read as pad_ports[0].word_108 (the port record's base built once, +0x108), not the flat pad_pressed with
 * an address of its own, and the combine block records the old index as part_index[0] straight after loading it as
 * an unsigned short, before it advances item_index (that statement order is what puts the part_index store in the
 * branch's delay slot)).
 * The items page's input. The pressed word is the live pad port's +0x108
 * (screen.h's pad_pressed): bit 4 goes to the map page, 8 to the journal,
 * 0x8000 to the weapons page (sound 0x158); Up (0x1000) and Down (0x4000)
 * move the centre entry (messages 0x27 to the old and 0x28 to the new,
 * slide +-1, sound 0x157; with 2 or 3 entries the ends stop, with 4 or more
 * they wrap); Cross uses the entry and equips, closing the menu if the entry
 * was a weapon; Square (0x80) starts a combine from a kind 0x1c entry, which
 * records the old index as part 0 and the entry's kind, advances the centre
 * and counts the part; Triangle (0x10) closes the menu. Returns 1 if Cross
 * used something (verified). */
#include "inventory_menu.h"
#include "actor_kind.h"

int inv_items_input(void)
{
    int used = 0;
    Weapon *current = inventory_item_at(inventory_menu.item_index);
    int count = inventory_count();

    if (pad_ports[0].word_108 & 4) {
        MENU_VIEW()->page = MENU_PAGE_MAP;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 8) {
        MENU_VIEW()->page = MENU_PAGE_JOURNAL;
        ui_sound_play(0x158);
    }
    if ((pad_ports[0].word_108 & 0x1000) && count >= 2) {
        int next = inventory_menu.item_index + 1;

        if (!(next < count) && count >= 4)
            next = 0;
        if (inventory_item_at(next)) {
            if (current)
                actor_send_message(&current->actor, 0, MSG_UNHIGHLIGHT, 0, 0);
            inventory_menu.item_index = next;
            current = inventory_item_at((short)next);
            if (current)
                actor_send_message(&current->actor, 0, MSG_HIGHLIGHT, 0, 0);
            inventory_menu.item_slide = 1.0f;
            ui_sound_play(0x157);
        }
    }
    if ((pad_ports[0].word_108 & 0x4000) && count >= 2) {
        int next = inventory_menu.item_index - 1;

        if (next < 0 && count >= 4)
            next = count - 1;
        if (inventory_item_at(next)) {
            if (current)
                actor_send_message(&current->actor, 0, MSG_UNHIGHLIGHT, 0, 0);
            inventory_menu.item_index = next;
            current = inventory_item_at((short)next);
            if (current)
                actor_send_message(&current->actor, 0, MSG_HIGHLIGHT, 0, 0);
            inventory_menu.item_slide = -1.0f;
            ui_sound_play(0x157);
        }
    }
    if (pad_ports[0].word_108 & 0x8000) {
        MENU_VIEW()->page = MENU_PAGE_WEAPONS;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x40) {
        used = inventory_use_selected();
        inventory_equip_selected_weapon();
        if (used) {
            ingame_menu_close();
            ui_sound_play(0x15a);
        }
    }
    if ((pad_ports[0].word_108 & 0x80) && count >= 2 && current->actor.kind == KIND_MERGE_ITEM) {
        unsigned short old_index;

        inventory_cursor_reset();
        old_index = inventory_menu.item_index;
        inventory_menu.part_index[0] = old_index;
        inventory_menu.item_index = old_index + 1;
        inventory_menu.part_count = inventory_menu.part_count + 1;
        inventory_menu.part_kind[0] = current->actor.kind;
        if (!(inventory_menu.item_index < count))
            inventory_menu.item_index = 0;
        MENU_VIEW()->page = MENU_PAGE_COMBINE;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x10) {
        ingame_menu_close();
        ui_sound_play(0x15a);
    }
    return used;
}
