/* screen56_enter 0x17bfa0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Opens the memory-card prompt (style 4) twice when game_state is 0x4a (first the string at offset 0x761c of the
 * string table, third argument 0), once otherwise; the last one uses the string at 0x7717 with the third argument
 * 0 in game state 0x4a else -3; pauses (sub-mode 2) (verified from the words; roles inferred). */
#include "screen.h"

void screen56_enter(void)
{
    int back = -3;

    if (game_state == 0x4a) {
        back = 0;
        card_prompt(strings_res + 0x761c, 4, 0, 0);
    }
    pad_pressed = 0;
    card_prompt(strings_res + 0x7717, 4, back, 0);
    game_sub_mode = 2;
}
