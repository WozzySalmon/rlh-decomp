/* screen52_enter 0x17bea8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Opens the memory-card prompt (style 4) with the string at offset 0x748c of the string table; its third argument
 * is back = ~screen_stack_position_of(62), or back + 1 unless -screen_depth() < back; pauses (sub-mode 2)
 * (verified from the words; roles inferred). */
#include "screen.h"

void screen52_enter(void)
{
    int back = ~screen_stack_position_of(62);
    int c = back + 1;

    if (-screen_depth() < back)
        c = back;
    pad_pressed = 0;
    card_prompt(strings_res + 0x748c, 4, c, 0);
    game_sub_mode = 2;
}
