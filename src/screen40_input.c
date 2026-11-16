/* screen40_input 0x174c98: UNCHECKED (match_check.py: NO MATCH, 23 words differ, ours 160 words, original 160,
 * 2026-11-09,
 * with the game's assembler; every word outside the down-step block (+0x130 to +0x1a0) is the original's. There, the
 * original loads top with lbu, keeps that byte in a3 so its sign-extension is computed from it and the same byte serves
 * `top + 1` later, and its if/else is one `bne` to the join with the then-store in the delay slot; ours has the cast
 * folded into an lb, reloads the byte for `top + 1`, and so needs a second, unconditional branch). The save list's input
 * (screen 40) (inferred). The same card-status check as screen39_input; D-pad up/down move the row and top entry with
 * their own limits (count at 0x40fed4); 0x10 pops; 0x80 pushes screen 47 when an entry is selected and plays sound 343;
 * 0x40 on an entry clears the choice and pushes screen 41, otherwise pushes screen 60 (verified from the disassembly;
 * meanings of the screens inferred). */
#include "ui_draw.h"
#include "hud.h"
#include "input.h"
#include "card_menu.h"

OWN(0x40fed0, int card_list_count);   /* how many entries the list holds (verified use; the writer is card_build_save_slot_list) */
OWN(0x40fed4, int card_list_limit);   /* a second count the list keeps (open) */

void screen40_input(void)
{
    unsigned int cached;

    card_get();
    cached = card_get_status_flags_cached(card_object, 0);
    card_get();
    if (cached != card_get_status_flags(card_object, 0)) {
        screen_push_enter(62, 1);
        return;
    }
    if (game_state != 0)
        game_sub_mode = 2;
    if (pad_ports[0].word_108 & 0x1000) {
        unsigned char row = menu_block.card_list.row;

        menu_block.card_list.row = row - 1;
        if (menu_block.card_list.row < 0) {
            unsigned char top = menu_block.card_list.top;

            menu_block.card_list.row = row;
            menu_block.card_list.top = top - 1;
            if (menu_block.card_list.top < 0)
                menu_block.card_list.top = top;
        }
        ui_sound_play(344);
    }
    if (pad_ports[0].word_108 & 0x4000) {
        unsigned char row = menu_block.card_list.row;
        unsigned char top = menu_block.card_list.top;

        signed char next = row + 1;

        if (next < (signed char)top + card_list_limit)
            menu_block.card_list.row = next;
        else
            menu_block.card_list.row = row;
        if (menu_block.card_list.row >= 4) {
            unsigned char shown = menu_block.card_list.row;

            menu_block.card_list.top = top + 1;
            if (!(menu_block.card_list.top < 5))
                menu_block.card_list.top = top;
            menu_block.card_list.row = shown - 1;
        }
        ui_sound_play(344);
    }
    if (pad_ports[0].word_108 & 0x10) {
        screen_pop();
        ui_sound_play(346);
    }
    if (pad_ports[0].word_108 & 0x80) {
        if (menu_block.card_list.top + menu_block.card_list.row < card_list_count)
            screen_push_enter(47, 1);
        ui_sound_play(343);
    }
    if (pad_ports[0].word_108 & 0x40) {
        if (menu_block.card_list.top + menu_block.card_list.row < card_list_count) {
            menu_block.card_list.choice = 0;
            screen_push_enter(41, 1);
        } else
            screen_push_enter(60, 1);
        ui_sound_play(346);
    }
}
