/* model_first_atomic 0x1c1e08: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the null
 * test comes before the local's initialiser, which keeps the 0 store in the call block and lets the prologue's ra
 * save fill the test's delay slot).
 * The first atomic of a clump that has geometry and is rendered, or 0 (also for a null clump). */
#include "model.h"

void *model_first_atomic(void *clump)
{
    void *atomic;

    if (!clump)
        return 0;
    atomic = 0;
    RpClumpForAllAtomics(clump, (void *)model_first_atomic_cb, &atomic);
    return atomic;
}
