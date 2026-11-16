/* model_first_material 0x1c2570: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the test is `if
 * (skin || atomic)` with the expression in the then arm and `return 0` after it, so the second test branches to
 * the shared epilogue with 0 in its delay slot instead of branching around a return-0 block).
 * The first material of the clump's
 * main atomic (the one model_find_geometry picks). With a skin present the
 * atomic is not checked for null (as the original). */
#include "model.h"

void *model_first_material(void *clump)
{
    void *skin = model_find_skin(clump);
    void *atomic = model_find_geometry(clump);

    if (skin || atomic)
        return **(void ***)((char *)ATOMIC_GEOMETRY(atomic) + 0x20);
    return 0;
}
