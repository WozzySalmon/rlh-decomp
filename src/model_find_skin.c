/* model_find_skin 0x1c1da0: the skin of the first skinned atomic of a clump, or 0 (also for a null clump). */
#include "model.h"

void *model_find_skin(void *clump)
{
    void *skin = 0;

    if (!clump)
        return 0;
    RpClumpForAllAtomics(clump, (void *)model_find_skin_cb, &skin);
    return skin;
}
