/* screen_push_enter 0x16ef78: pushes a screen with its exit/enter calls; a nonzero second argument pauses the sounds but the ambience (verified). */
#include "screen.h"

void sound_pause_except_ambience(int a0);     /* 0x1564a8 */

void screen_push_enter(int screen, int a1)
{
    screen_run_exit();
    screen_top = screen;
    screen_stack[screen_count] = screen;
    screen_count++;
    screen_run_enter();
    if (a1)
        sound_pause_except_ambience(1);
}
