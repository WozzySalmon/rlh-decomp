/* screen_pop_to_game 0x16ef40: Leaves every stacked screen but the first: runs the top's exit, restacks screen 0 and
 * resumes the sounds (verified). */
#include "screen.h"
OWN(0x40fc7c, unsigned char screen_count);   /* reached gp-relative in the original (own_fix.py) */

void screen_pop_to_game(void)
{
    screen_run_exit();
    screen_count = 1;
    screen_top = screen_stack[0];
    screen_run_enter();
    sound_resume_all(1);
}
