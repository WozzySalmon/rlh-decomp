/* screen49_enter 0x17c260: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Quit to the main menu: game_over_set_state with the four bytes at 0x40fc30 (verified), level_request(0), load
 * mode 1, back to sub-mode 0, sounds resumed, then pops to the game screen (verified from the words; roles
 * inferred). */
#include "screen.h"
#include "save.h"

void screen49_enter(void)
{
    game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 0, black_tint[3], 1, 0);
    level_request(0);
    save_set_load_mode(1);
    game_sub_mode = 0;
    sound_resume_all(0);
    screen_pop_to_game();
}
