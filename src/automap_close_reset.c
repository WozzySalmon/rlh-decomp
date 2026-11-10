/* automap_close_reset 0x16a420: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Closing the automap page clears its
 * opened flag (verified). */
#include "screen.h"

void automap_close_reset(void)
{
    automap_clear_flag();
}
