/* level_request 0x1931f0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Asks for level `level` (up to 100): stored,
 * pending, and a half-second fade out (verified). */
#include "path.h"
#include "screen.h"

void level_request(unsigned int level)
{
    if (level <= 100) {
        level_requested = level;
        level_request_pending = 1;
        screen_fade(0.5f);
    }
}
