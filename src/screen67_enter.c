/* screen67_enter 0x17c210: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Pauses (sub-mode 2) and opens the memory-card prompt with the string at offset 0x6fc2 of the string table (style
 * 2) as a tail call (verified from the words; roles inferred). */
#include "screen.h"

void screen67_enter(void)
{
    game_sub_mode = 2;
    card_prompt(strings_res + 0x6fc2, 2, 0, 0);
}
