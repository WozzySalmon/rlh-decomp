/* script_effects_reset 0x1c7470: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * clears every effect pool and resets the particle bursts (verified from the words and the port's note). */
#include "fx.h"
#include "burst.h"

void script_effects_reset(void)
{
    effect_pools_clear();
    particle_burst_reset();
}
