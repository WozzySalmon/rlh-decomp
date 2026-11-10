/* model_find_geometry 0x1c1e88: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The rendered atomic of a clump with the most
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
