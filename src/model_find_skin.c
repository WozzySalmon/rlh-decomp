/* model_find_skin 0x1c1da0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since skin is cleared
 * after the null check, so the return 0 block sits between the test and the body).
 * The skin of the first skinned atomic of a clump, or 0 (also for a null clump). */
#include "model.h"

void *model_find_skin(void *clump)
{
    void *skin;

    if (!clump)
        return 0;
    skin = 0;
    RpClumpForAllAtomics(clump, (void *)model_find_skin_cb, &skin);
    return skin;
}
