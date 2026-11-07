/* screen_push 0x16eff0: pushes a screen on the stack without calling exit or enter (verified). */
#include "screen.h"

void screen_push(int screen)
{
    screen_stack[screen_count] = screen;
    screen_count++;
}
