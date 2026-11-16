/* player_clear_breathing 0x1407b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Clears the four breathing words at 0x2b85c0 (verified). */
#include "player.h"
#include "system.h"

void player_clear_breathing(void)
{
    memset(&breath_on, 0, 16);
}
