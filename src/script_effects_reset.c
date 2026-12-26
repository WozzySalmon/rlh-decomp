/* script_effects_reset 0x1c7470: Clears every effect pool and resets the particle bursts (verified from the words and
 * the port's note). */
#include "fx.h"
#include "burst.h"

void script_effects_reset(void)
{
    effect_pools_clear();
    particle_burst_reset();
}
