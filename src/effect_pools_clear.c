/* effect_pools_clear 0x1c2d98: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * clears the spark pool then the beam pool (verified from the words and the port's note). */
#include "fx.h"

void effect_pools_clear(void)
{
    particle_pool_clear();
    beam_pool_clear();
}
