/* effect_random_seed 0x17caa8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * seeds the effect system's random numbers with the argument: VU0's R register (vrinit, from the seed as a float),
 * the C library's srand, and the particle seed word; returns 1 (verified from the words; role inferred). */
#include "effect.h"
#include "system.h"
#include "rand.h"

int effect_random_seed(int seed)
{
    float v[4] __attribute__((aligned(16)));

    v[0] = (float)seed;
    __asm__ __volatile__(
        "lqc2 $vf1, %0\n\t"
        "vrinit R, $vf1x"
        : : "m"(*v));
    particle_random_seed = seed;
    srand(seed);
    return 1;
}
