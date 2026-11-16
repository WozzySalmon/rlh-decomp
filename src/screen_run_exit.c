/* screen_run_exit 0x16ee48: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own gp-relative
 * globals declared OWN (own_fix.py)).
 * Runs the top screen's exit function, if it has one (verified). */
#include "screen.h"
OWN(0x40fc80, int screen_top);   /* reached gp-relative in the original (own_fix.py) */

void screen_run_exit(void)
{
    ScreenEntry *entry = screen_table[screen_top];

    if (entry->exit)
        entry->exit();
}
