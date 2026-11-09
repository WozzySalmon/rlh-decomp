/* screen05_enter 0x16d7a8, the match checker's test case (matching trial 2026-11-08): sets byte 5 of
 * menu_load_state (AT_ABS: the game builds its address) to the opposite of this file's own toggle word
 * (OWN: gp-relative). The word's meaning is open. */
#include "screen.h"

OWN(0x40fd04, int screen05_toggle);

void screen05_enter(void)
{
    int value = screen05_toggle ^ 1;    /* a named local keeps the word load (lw); without it GCC narrows it to lbu */

    menu_load_state[5] = value;
}
