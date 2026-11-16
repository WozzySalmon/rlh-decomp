/* screen65_enter 0x16db98: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Resets the chapter choice to 0 (verified). */
#include "screen.h"

void screen65_enter(void)
{
    menu_block.bytes[4] = 0;
}
