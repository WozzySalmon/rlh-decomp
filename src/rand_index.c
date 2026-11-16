/* rand_index 0x1cf648: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/rand_index.c)).
 * A random integer from 0 to count, rand() scaled by count and rounded to nearest in 64 bits (as rand_int_range
 * does). */
#include "rand.h"
#include "system.h"

int rand_index(int count)
{
    long long n;

    n = (long long)count;   /* nudge: widened before the call, as the original does */
    return (int)(((unsigned long long)(n * rand()) + 0x3fffffff) / 0x7fffffff);
}
