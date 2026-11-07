/* screen_run_enter 0x16ee88: runs the top screen's enter function, if it has one (verified). */
#include "screen.h"

void screen_run_enter(void)
{
    ScreenEntry *entry = screen_table[screen_top];

    if (entry->enter)
        entry->enter();
}
