/* screen48_enter 0x17bd88: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Opens the memory-card prompt with the string at offset 0x73f3 of the string table (style 3); its third argument
 * is -screen_stack_position_of(48), its fourth 49; pauses (sub-mode 2) (verified from the words; roles inferred).
 */
#include "screen.h"

void screen48_enter(void)
{
    int back = -screen_stack_position_of(48);

    pad_pressed = 0;
    card_prompt(strings_res + 0x73f3, 3, back, 49);
    game_sub_mode = 2;
}
