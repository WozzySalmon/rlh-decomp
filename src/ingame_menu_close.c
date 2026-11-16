/* ingame_menu_close 0x172a90: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own gp-relative
 * globals declared OWN (own_fix.py)).
 * Closes the in-game menu: tints back out
 * (10 frames), returns to play through screen 0x12, switches the player to
 * the remembered weapon if it differs, plays sound 0x15c (verified). */
#include "screen.h"
#include "inventory_menu.h"
OWN(0x40fc30, unsigned char black_tint[4]);   /* reached gp-relative in the original (own_fix.py) */

void ingame_menu_close(void)
{
    game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 1, 0);
    screen_pop_to_game();
    screen_push_enter(0x12, 0);
    inventory_equip_selected_weapon();
    ui_sound_play(0x15c);
}
