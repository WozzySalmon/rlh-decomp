/* screen10_cb4 0x1787d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Marks the inventory's cursor record as on the item list (verified from the disassembly; role inferred by the port's
 * notes: a page flag). */
#include "inventory_menu.h"

void screen10_cb4(void)
{
    inventory_menu.items_page = 1;
}
