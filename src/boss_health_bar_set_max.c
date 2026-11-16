/* boss_health_bar_set_max 0x16fc80: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Sets the boss health bar's full value. */
#include "creature.h"

void boss_health_bar_set_max(int max)
{
    boss_bar_max = max;
}
