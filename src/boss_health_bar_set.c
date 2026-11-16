/* boss_health_bar_set 0x16fc78: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Sets the boss whose health bar is shown; 0 clears it. */
#include "creature.h"

void boss_health_bar_set(Actor *boss)
{
    boss_bar_actor = boss;
}
