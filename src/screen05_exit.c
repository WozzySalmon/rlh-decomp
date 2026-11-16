/* screen05_exit 0x16d7c0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Clears byte 5 of the shared menu block (inferred). */
#include "screen.h"

void screen05_exit(void)
{
    menu_block.bytes[5] = 0;
}
