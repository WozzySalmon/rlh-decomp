/* creature_level_reset 0x1250f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Resets the creature state for a new level and the boss stage (verified). */
#include "creature_update.h"

void creature_level_reset(void)
{
    creature_reset_counter();
    creature_jumps_clear();
    creature_slots_clear();
    creature_shake_slots_clear();
    boss_state_reset();
    creature_burns_clear();
    boss_stage = 0;
}
