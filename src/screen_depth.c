/* screen_depth 0x16f0e8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * How many screens are stacked. */
#include "screen.h"

int screen_depth(void)
{
    return screen_count;
}
