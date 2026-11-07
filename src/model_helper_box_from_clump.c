/* model_helper_box_from_clump 0x1be720: builds *box from the helper atomics of a clump; returns 1 when there was at least one, else 0. */
#include "model.h"
#include "system.h"

void *memset(void *dst, int value, unsigned int size);   /* 0x28c468 */

int model_helper_box_from_clump(void *clump, RwBBox *box)
{
    HelperBoxData data;

    memset(&data, 0, 8);
    data.box = box;
    data.empty = 1;
    RpClumpForAllAtomics(clump, (void *)model_helper_atomic_add_to_box, &data);
    return data.empty ^ 1;
}
