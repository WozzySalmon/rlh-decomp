/* model_helper_box_from_clump 0x1be720: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * change decomp-permuter found (2026-11-13; research/permuter/tries/model_helper_box_from_clump.c)).
 * Builds *box from the helper atomics of a clump; returns 1 when there was at least one, else 0. */
#include "model.h"
#include "system.h"


int model_helper_box_from_clump(void *clump, RwBBox *box)
{
    HelperBoxData *p;
    HelperBoxData data;

    p = &data;   /* nudge: the address through a variable, as the original builds it */
    memset(p, 0, 8);
    data.box = box;
    data.empty = 1;
    RpClumpForAllAtomics(clump, (void *)model_helper_atomic_add_to_box, &data);
    return data.empty ^ 1;
}
