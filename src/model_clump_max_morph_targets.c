/* model_clump_max_morph_targets 0x1be560: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * the largest morph-target count among a clump's atomics' geometries (verified: the port's note). */
#include "model.h"

int model_clump_max_morph_targets(void *clump)
{
    int max = 0;

    RpClumpForAllAtomics(clump, (void *)model_morph_targets_cb, &max);
    return max;
}
