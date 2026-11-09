/* screen60_input 0x1754e0: byte for byte the original's (match_check.py: MATCH, 2026-11-08). Saves the game to the
 * selected slot (screen 60) (inferred): save_game_to_memory(game_state, 41); on failure pushes screen 54, otherwise
 * rebuilds the slot list, pops two screens and pushes screen 55 (verified from the disassembly). */
#include "card_menu.h"
#include "save.h"

void screen60_input(void)
{
    if (save_game_to_memory(game_state, 41) <= 0) {
        screen_push_enter(54, 1);
        return;
    }
    card_build_save_slot_list();
    screen_pop_n(2);
    screen_push_enter(55, 1);
}
