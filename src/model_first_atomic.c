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

/* model_find_geometry_cb 0x1c1e40 (no export entry: in model_first_atomic's range): RpClumpForAllAtomics
 * callback: of the atomics that have geometry and the render flag (4), keeps in best[0] the one with the most
 * vertices so far (their count in best[1]); returns the atomic, so the walk goes on (verified from the words). */
void *model_find_geometry_cb(void *atomic, int *best)
{
    RpAtomic *a = atomic;

    if (a->geometry && (a->flags & 4)) {
        int n = a->geometry->numVertices;

        if (best[1] < n) {
            best[1] = n;
            best[0] = (int)atomic;
        }
        return atomic;   /* its own return: the original has two (verified) */
    }
    return atomic;
}
