/* screen10_cb4 0x1787d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Sets the word at 0x30fbe4 (inside inventory_menu, past its +0x1a gap) to 1 (verified from the disassembly; role
 * inferred by the port's notes: a page flag). */
#include "inventory_menu.h"

void screen10_cb4(void)
{
    *(int *)(inventory_menu.unknown_1a + 2) = 1;
}
