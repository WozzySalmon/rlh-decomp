/* explosion_curve_value 0x1d5ef0: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 40 words, original 40; only which of keys/values the two address registers hold in the last interpolation). Piecewise-linear lookup: finds the first interval whose upper key (keys[i + 1]) is not below x, returns values[0] or values[count] at the ends, else interpolates between keys[count - 1] and keys[count] (the words index with count, not i; verified from the words, so the middle case reads like a bug of the original's). */
#include "explosion.h"

float explosion_curve_value(float x, int count, float *keys, float *values)
{
    int i = 0;
    float t0, v0;

    while (i < count && keys[i + 1] < x)
        i++;
    if (i == 0)
        return values[0];
    if (i == count)
        return values[count];
    keys += count;
    values += count;
    t0 = keys[-1];
    v0 = values[-1];
    return v0 + (values[0] - v0) * (x - t0) / (keys[0] - t0);
}
