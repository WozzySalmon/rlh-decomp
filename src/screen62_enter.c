/* screen62_enter 0x17c140: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Opens the memory-card prompt with the string at offset 0x7069 of the string table (style 2); clears the pad's
 * pressed bits and pauses (sub-mode 2). */
#include "screen.h"

void screen62_enter(void)
{
    pad_pressed = 0;
    card_prompt(strings_res + 0x7069, 2, 0, 0);
    game_sub_mode = 2;
}
