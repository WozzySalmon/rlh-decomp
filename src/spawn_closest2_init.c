/* spawn_closest2_init 0x17ca20: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * clears the effect zone's running-effect handle (verified from the words). */
#include "effect.h"

void spawn_closest2_init(Actor *actor)
{
    EFFECT_ZONE_DATA(actor)->handle = 0;
}
