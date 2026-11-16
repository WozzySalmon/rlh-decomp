/* screen07_enter 0x16eba8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Entering the control-scheme picker (screen 7): the slider/cursor
 * (byte 5 of the menu_block block) starts at the current control scheme (verified from the words; the screen's role inferred). */
#include "screen.h"
#include "pad_input.h"

void screen07_enter(void)
{
    menu_block.bytes[5] = control_scheme;
}
