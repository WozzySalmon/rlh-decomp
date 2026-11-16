/* rand_int_range 0x1cf6a0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/rand_int_range.c)).
 * A random integer from lo to hi, rand()'s
 * 0..RAND_MAX scaled to (hi - lo) and rounded to nearest, in 64 bits. */
#include "system.h"

#define RAND_MAX 0x7fffffff

int rand_int_range(int lo, int hi)
{
    long long span = hi - lo;

    return (int)((unsigned long long)(span * rand() + RAND_MAX / 2) / RAND_MAX) + lo;
}
