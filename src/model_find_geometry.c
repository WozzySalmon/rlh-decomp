/* model_find_geometry 0x1c1e88: the rendered atomic of a clump with the most
 * vertices (model_find_geometry_cb keeps it), or 0 (also for a null clump). */
#include "model.h"

void *model_find_geometry(void *clump)
{
    int best[2];

    if (!clump)
        return 0;
    best[0] = 0;
    best[1] = 0;
    RpClumpForAllAtomics(clump, (void *)model_find_geometry_cb, best);
    return (void *)best[0];
}
