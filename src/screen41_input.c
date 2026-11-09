/* screen41_input 0x175230: byte for byte the original's (match_check.py: MATCH, 2026-11-08,
 * with the game's assembler). The confirm prompt's input (screen 41) (inferred). A changed
 * card status pops the screen and pushes 62; D-pad left / right (0x8000 / 0x2000) flip the choice between 0 and 1 (sound
 * 344); 0x10 pops; 0x40 pops (choice 0), or pops, pushes screen 60 and then 59 (choice 1) (verified from the
 * disassembly). */
#include "ui_draw.h"
#include "hud.h"
#include "input.h"
#include "card_menu.h"


void screen41_input(void)
{
    unsigned int cached;

    card_get();
    cached = card_get_status_flags_cached(card_object, 0);
    card_get();
    if (cached != card_get_status_flags(card_object, 0)) {
        screen_pop();
        screen_push_enter(62, 1);
        return;
    }
    if (game_state != 0)
        game_sub_mode = 2;
    if (pad_ports[0].word_108 & 0x8000) {
        menu_block.card_list.choice = menu_block.card_list.choice - 1;
        if (menu_block.card_list.choice < 0)
            menu_block.card_list.choice = 1;
        ui_sound_play(344);
    }
    if (pad_ports[0].word_108 & 0x2000) {
        menu_block.card_list.choice = menu_block.card_list.choice + 1;
        if (menu_block.card_list.choice >= 2)
            menu_block.card_list.choice = 0;
        ui_sound_play(344);
    }
    if (pad_ports[0].word_108 & 0x10) {
        screen_pop();
        ui_sound_play(346);
    }
    if (pad_ports[0].word_108 & 0x40) {
        if (menu_block.card_list.choice == 0)
            screen_pop();
        else {
            screen_pop();
            screen_push(60);
            screen_push_enter(59, 1);
        }
        ui_sound_play(346);
    }
}
