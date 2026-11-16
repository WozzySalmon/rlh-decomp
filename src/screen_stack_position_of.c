/* screen_stack_position_of 0x16f080: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * how far down the screen stack a screen is, counting the top as 1; screen_count when it is not stacked.
 * A negative screen number returns 1 minus it (verified from the words). */
#include "screen.h"

OWN(0x40fc7c, unsigned char screen_count);

int screen_stack_position_of(int screen)
{
    int index;
    int position = 0;

    if (screen < 0) {
        position = -screen;
        return position + 1;
    }
    for (index = screen_count - 1; index >= 0; index--) {
        position++;
        if (screen_stack[index] == screen)
            break;
    }
    return position;
}
