/* screen61_enter 0x17c0f8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Opens the memory-card prompt with the string at offset 0x70ed of the string table (style 2, third argument 0),
 * clears the pad's pressed bits and pauses (sub-mode 2) (verified from the words; roles inferred). */
#include "screen.h"

void screen61_enter(void)
{
    pad_pressed = 0;
    card_prompt(strings_res + 0x70ed, 2, 0, 0);
    game_sub_mode = 2;
}
