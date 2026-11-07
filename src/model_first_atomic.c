/* model_first_atomic 0x1c1e08: the first atomic of a clump that has geometry and is rendered, or 0 (also for a null clump). */
#include "model.h"

void *model_first_atomic(void *clump)
{
    void *atomic = 0;

    if (!clump)
        return 0;
    RpClumpForAllAtomics(clump, (void *)model_first_atomic_cb, &atomic);
    return atomic;
}
