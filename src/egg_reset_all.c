/* egg_reset_all 0x130478: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The level-load reset of the egg systems (verified): clears the egg spawner list, then (tail call) the egg sack state. */
#include "level.h"
#include "egg.h"

void egg_reset_all(void)
{
    egg_list_clear();
    egg_state_clear();
}
