/* inventory_cursor_reset 0x177280: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Clears the combine choice and the chosen parts. */
#include "inventory_menu.h"

void inventory_cursor_reset(void)
{
    int i;

    MENU_VIEW()->choice = -1;
    inventory_menu.part_count = 0;
    for (i = 0; i < 2; i++) {
        inventory_menu.part_index[i] = 0;
        inventory_menu.part_kind[i] = 0;
    }
}
