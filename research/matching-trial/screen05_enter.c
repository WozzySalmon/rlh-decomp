/* screen05_enter 0x16d7a8: matching trial (MATCH, 2026-11-08). Sets byte 5 of
 * menu_load_state to the opposite of this file's own toggle word. The word's
 * meaning is open. */
#include "screen.h"

static int screen05_toggle;     /* 0x40fd04: this file's own small global, so gp-relative (verified by the match) */

void screen05_enter(void)
{
    int value = screen05_toggle ^ 1;    /* a named local keeps the word load (lw); without it GCC narrows it to lbu */

    menu_load_state[5] = value;
}
