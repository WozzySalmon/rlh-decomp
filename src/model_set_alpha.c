/* model_set_alpha 0x1c2720: Sets the effects alpha value of every atomic of a clump (verified from the words). */
#include "model.h"

void model_set_alpha(void *model, float alpha)
{
    float value = alpha;

    RpClumpForAllAtomics(model, model_set_alpha_cb, &value);
}
