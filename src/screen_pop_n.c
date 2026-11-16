/* screen_pop_n 0x16f0f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * pops count screens off the screen stack, running the exit callback for each, then runs the enter callback of the
 * screen
 * left on top; screen_top is refreshed after each pop (verified from the words). */
#include "screen.h"

OWN(0x40fc7c, unsigned char screen_count);
OWN(0x40fc80, int screen_top);

void screen_pop_n(int count)
{
    while (count != 0) {
        count--;
        screen_run_exit();
        screen_count--;
        screen_top = screen_stack[screen_count - 1];
    }
    screen_run_enter();
}
