/* explosion_curve_value 0x1d5ef0: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * Piecewise-linear lookup: finds the first interval whose upper key (keys[i + 1]) is not below x, returns
 * values[0] or values[count] at the ends, else interpolates between keys[count - 1] and keys[count]. The middle
 * case uses the interval count, not the index i the loop found (verified: the words divide by keys[count] -
 * keys[count - 1]); an original bug, kept. */
#include "explosion.h"

float explosion_curve_value(float x, int count, float *keys, float *values)
{
    int i = 0;

    while (i < count && keys[i + 1] < x)
        i++;
    if (i == 0)
        return values[0];
    if (i == count)
        return values[count];
    return values[count - 1] + (values[count] - values[count - 1]) * (x - keys[count - 1]) / (keys[count] - keys[count - 1]);
}
