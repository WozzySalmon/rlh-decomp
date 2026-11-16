/* screen_push 0x16eff0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own gp-relative
 * globals declared OWN (own_fix.py)).
 * Pushes a screen on the stack without calling exit or enter (verified). */
#include "screen.h"
OWN(0x40fc7c, unsigned char screen_count);   /* reached gp-relative in the original (own_fix.py) */

void screen_push(int screen)
{
    screen_stack[screen_count] = screen;
    screen_count++;
}
