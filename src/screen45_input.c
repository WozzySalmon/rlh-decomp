/* screen45_input 0x17ae20: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Pops the screen (a tail call to screen_pop; verified from the words). */
#include "screen.h"

void screen45_input(void)
{
    screen_pop();
}
