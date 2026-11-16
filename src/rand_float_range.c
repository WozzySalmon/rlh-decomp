/* rand_float_range 0x1cf700: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * A random float from low to high (rand() times 2^-31 times the span, plus low). */
#include "rand.h"
#include "system.h"

float rand_float_range(float low, float high)
{
    return (float)rand() * 4.6566128730773926e-10f * (high - low) + low;
}
