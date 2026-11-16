/* fade_active 0x16ec20: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Nonzero while the tint's frame count has not run out (verified). */
#include "screen.h"

int fade_active(void)
{
    return screen_tint.frames_left != 0;
}
