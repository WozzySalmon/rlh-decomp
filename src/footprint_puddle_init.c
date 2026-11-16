/* footprint_puddle_init 0x1b2c40: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * A puddle starts with its whole wetness, 1.0. */
#include "footprint.h"

void footprint_puddle_init(Actor *puddle)
{
    PUDDLE_WETNESS(puddle) = 1.0f;
}
