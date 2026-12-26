/* screen_run_enter 0x16ee88: Runs the top screen's enter function, if it has one (verified). */
#include "screen.h"
OWN(0x40fc80, int screen_top);   /* reached gp-relative in the original (own_fix.py) */

void screen_run_enter(void)
{
    ScreenEntry *entry = screen_table[screen_top];

    if (entry->enter)
        entry->enter();
}
