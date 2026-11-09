/* model_set_colour 0x1c2790: UNCHECKED (match_check.py: NO MATCH, 16 words differ, ours 18 words, original 19; the original copies the colour argument to a2 first (daddu a2,a1) and stores the bytes in a different order; ours is one word shorter).
 * Sets a packed colour (red in the low byte, then green, blue, alpha) on every atomic of a clump (verified from the words). */
#include "model.h"

void model_set_colour(void *model, unsigned int colour)
{
    FxMaterialData data;
    unsigned int c = colour;
    unsigned int g = (c & 0xff00) >> 8;
    unsigned int b = (c >> 16) & 0xff;
    unsigned int a = c >> 24;

    data.colour[0] = c;
    data.colour[1] = g;
    data.colour[2] = b;
    data.colour[3] = a;
    RpClumpForAllAtomics(model, model_set_colour_cb, &data);
}
