/* screens_level_load 0x172e80: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Calls the level-load callback (slot 10, +0x28) of each of the 69 screens of the
 * screen table that has one (verified from the words). */
#include "level.h"
#include "screen.h"

void screens_level_load(void)
{
    ScreenEntry **entry = screen_table;
    int i;

    for (i = 68; i >= 0; i--) {
        ScreenEntry *screen = *entry++;

        if (screen->level_load)
            screen->level_load();
    }
}
