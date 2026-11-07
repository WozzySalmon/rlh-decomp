/* screen_pop_to_game 0x16ef40: leaves every stacked screen but the first: runs the top's exit, restacks screen 0 and resumes the sounds (verified). */
#include "screen.h"

void screen_pop_to_game(void)
{
    screen_run_exit();
    screen_count = 1;
    screen_top = screen_stack[0];
    screen_run_enter();
    sound_resume_all(1);
}
