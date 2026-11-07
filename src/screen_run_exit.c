/* screen_run_exit 0x16ee48: runs the top screen's exit function, if it has one (verified). */
#include "screen.h"

void screen_run_exit(void)
{
    ScreenEntry *entry = screen_table[screen_top];

    if (entry->exit)
        entry->exit();
}
