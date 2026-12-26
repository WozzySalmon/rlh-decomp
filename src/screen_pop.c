/* screen_pop 0x16f018: Pops the top screen (exit, then enter of the one below); resumes the sounds when one screen is
 * left (verified). */
#include "screen.h"
OWN(0x40fc7c, unsigned char screen_count);   /* reached gp-relative in the original (own_fix.py) */

void screen_pop(void)
{
    screen_run_exit();
    screen_count--;
    screen_top = screen_stack[screen_count - 1];
    screen_run_enter();
    if (screen_count < 2)
        sound_resume_all(1);
}
