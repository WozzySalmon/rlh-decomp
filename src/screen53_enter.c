/* screen53_enter 0x17bf10: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Opens the memory-card prompt with the string at offset 0x7518 of the string table (style 4, third argument 40),
 * clears the pad's pressed bits and pauses (sub-mode 2) (verified from the words; roles inferred). */
#include "screen.h"

void screen53_enter(void)
{
    pad_pressed = 0;
    card_prompt(strings_res + 0x7518, 4, 40, 0);
    game_sub_mode = 2;
}
