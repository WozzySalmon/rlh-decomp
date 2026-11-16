/* screen46_enter 0x17bcd8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Opens the memory-card prompt with the string at offset 0x7375 of the string table (style 3, a message with two
 * choices); its third argument is ~screen_stack_position_of(46) unless game_state is 0x4a (then 0), its fourth 61
 * (the screen the choice pushes); pauses (sub-mode 2) (verified from the words; roles inferred). */
#include "screen.h"

void screen46_enter(void)
{
    int back = ~screen_stack_position_of(46);

    pad_pressed = 0;
    if (game_state == 0x4a)
        back = 0;
    card_prompt(strings_res + 0x7375, 3, back, 61);
    game_sub_mode = 2;
}
