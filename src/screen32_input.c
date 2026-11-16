/* screen32_input 0x169b20: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Pops the screen (verified). */
#include "screen.h"

void screen32_input(void)
{
    screen_pop();
}
