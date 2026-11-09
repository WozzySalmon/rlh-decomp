/* model_set_alpha_cb 0x1c26e8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * RpClumpForAllAtomics callback of model_set_alpha: sets the effects alpha value of an atomic that has geometry; returns the atomic (verified from the words). */
#include "model.h"

void *model_set_alpha_cb(void *atomic, float *alpha)
{
    if (ATOMIC_GEOMETRY(atomic))
        fx_material_set_alpha_value(atomic, *alpha);
    return atomic;
}
