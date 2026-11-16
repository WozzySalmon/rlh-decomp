/* screen68_enter 0x17c238: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Pauses (sub-mode 2) and opens the memory-card prompt with the string at offset 0x6f1b of the string table (style
 * 2) as a tail call (verified from the words; roles inferred). */
#include "screen.h"

void screen68_enter(void)
{
    game_sub_mode = 2;
    card_prompt(strings_res + 0x6f1b, 2, 0, 0);
}
