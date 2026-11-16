/* ingame_menu_open 0x172a18: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own gp-relative
 * globals declared OWN (own_fix.py)).
 * Opens the in-game menu: remembers the held
 * weapon, pushes screen 9 and the opening screen 0x11, starts the black
 * tint (10 frames), plays sound 0x15b and sets the pause mode 2 (verified). */
#include "screen.h"
#include "player.h"
OWN(0x40fc30, unsigned char black_tint[4]);   /* reached gp-relative in the original (own_fix.py) */

void ingame_menu_open(void)
{
    ingame_menu_set_mode((Actor *)((Player *)controlled_actor)->weapon);
    screen_push(9);
    screen_push_enter(0x11, 1);
    game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 0, 1);
    ui_sound_play(0x15b);
    game_sub_mode = 2;
}
