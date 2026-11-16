/* inventory_draw_hook 0x177238: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * An empty hook with a
 * 528-byte frame (verified); screen10_draw hands it the word at 0x30fbf0. The frame is an unused local array of that
 * size. */
#include "inventory_menu.h"

void inventory_draw_hook(int a0)
{
    char unused[528];
}
