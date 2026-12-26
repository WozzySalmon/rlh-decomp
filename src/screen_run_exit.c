/* screen_run_exit 0x16ee48: Runs the top screen's exit function, if it has one (verified). */
#include "screen.h"
OWN(0x40fc80, int screen_top);   /* reached gp-relative in the original (own_fix.py) */

void screen_run_exit(void)
{
    ScreenEntry *entry = screen_table[screen_top];

    if (entry->exit)
        entry->exit();
}
