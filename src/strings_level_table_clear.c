/* strings_level_table_clear 0x1df3e0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Clears the 0x3600 bytes at 0x4ce940 (the smoke streak slots; the export names it for strings, role open). */
#include "smoke_streak.h"
#include "strings.h"
#include "system.h"

void strings_level_table_clear(void)
{
    memset(smoke_streaks, 0, sizeof(smoke_streaks));
}
