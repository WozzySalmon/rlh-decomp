/* footprint_puddle_init 0x1b2c40: A puddle starts with its whole wetness, 1.0. */
#include "footprint.h"

void footprint_puddle_init(Actor *puddle)
{
    PUDDLE_WETNESS(puddle) = 1.0f;
}
