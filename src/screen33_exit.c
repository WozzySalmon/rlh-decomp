/* screen33_exit 0x169af8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Leaving the main menu: clears the labels flag
 * (0x40fc20; verified). */
#include "screen.h"

void screen33_exit(void)
{
    main_menu_state.labels_shown = 0;
}
