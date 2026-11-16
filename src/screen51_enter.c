/* screen51_enter 0x17be58: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Opens the memory-card prompt with the string at offset 0x76c0 of the string table (style 4); its third argument
 * is -screen_stack_position_of(39); pauses (sub-mode 2) (verified from the words; roles inferred). */
#include "screen.h"

void screen51_enter(void)
{
    int back = -screen_stack_position_of(39);

    pad_pressed = 0;
    card_prompt(strings_res + 0x76c0, 4, back, 0);
    game_sub_mode = 2;
}
