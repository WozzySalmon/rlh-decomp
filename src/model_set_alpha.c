/* model_set_alpha 0x1c2720: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets the effects alpha value of every atomic of a clump (verified from the words). */
#include "model.h"

void model_set_alpha(void *model, float alpha)
{
    float value = alpha;

    RpClumpForAllAtomics(model, model_set_alpha_cb, &value);
}
