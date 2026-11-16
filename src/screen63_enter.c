/* screen63_enter 0x17c188: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The controller-removed screen: sets controller_state to 1, pauses (sub-mode 2) and opens the memory-card prompt
 * with the string at offset 0x6eb2 of the string table (style 0) as a tail call (verified from the words; roles
 * inferred). */
#include "screen.h"

void screen63_enter(void)
{
    controller_state = 1;
    game_sub_mode = 2;
    card_prompt(strings_res + 0x6eb2, 0, 0, 0);
}
