/* model_first_material 0x1c2570: the first material of the clump's
 * main atomic (the one model_find_geometry picks). With a skin present the
 * atomic is not checked for null (as the original). */
#include "model.h"

void *model_first_material(void *clump)
{
    void *skin = model_find_skin(clump);
    void *atomic = model_find_geometry(clump);

    if (!skin && !atomic)
        return 0;
    return **(void ***)((char *)ATOMIC_GEOMETRY(atomic) + 0x20);
}
