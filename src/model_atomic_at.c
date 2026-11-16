/* model_atomic_at 0x170a00: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * the Nth rendered atomic of a clump (0 when the clump is 0 or has fewer), found with a for-each-atomic callback
 * (0x1709b0, model_nth_atomic_cb) over the three words {N, count so far, result} (verified from the words; role inferred). */
#include "model.h"
#include "renderware.h"

void *model_atomic_at(void *clump, int index)
{
    int search[3];

    if (clump == 0)
        return 0;
    search[0] = index;
    search[1] = 0;
    search[2] = 0;
    RpClumpForAllAtomics(clump, model_nth_atomic_cb, search);
    return (void *)search[2];
}
