/* screen50_enter 0x17bdd8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Opens the memory-card prompt (style 4) with the string at offset 0x761c of the string table when game_state is
 * 0x4a (third argument 0), else the one at 0x75bc with the third argument ~screen_stack_position_of(62); pauses
 * (sub-mode 2) (verified from the words; roles inferred). */
#include "screen.h"

void screen50_enter(void)
{
    int back = ~screen_stack_position_of(62);

    pad_pressed = 0;
    if (game_state == 0x4a)
        card_prompt(strings_res + 0x761c, 4, 0, 0);
    else
        card_prompt(strings_res + 0x75bc, 4, back, 0);
    game_sub_mode = 2;
}
