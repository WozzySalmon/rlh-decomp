/* screen_set_cinematic 0x172e68: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the cinematic flag (nothing reads it; frontend-rules.md). */
#include "screen.h"

void screen_set_cinematic(int flag)
{
    screen_cinematic = flag;
}
