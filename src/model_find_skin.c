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

/* model_first_atomic_cb 0x1c1dd8 (no export entry: the export folds it into model_find_skin's range, so it is
 * written here, right after it, and compared as part of it). RpClumpForAllAtomics callback for
 * model_first_atomic: an atomic that has geometry and the render flag (4) is stored in *out and stops the walk
 * (returns 0); any other lets it go on (verified from the words). */
void *model_first_atomic_cb(void *atomic, void **out)
{
    RpAtomic *a = atomic;

    if (a->geometry && (a->flags & 4)) {
        *out = atomic;
        return 0;
    }
    return atomic;
}
