/* model_set_colour 0x1c2790: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Sets a packed colour (red in the low byte, then green, blue, alpha) on every atomic of a clump (verified from
 * the words); only the two masked bytes are named locals, the other two come straight from the parameter, which
 * keeps the original's register allocation. */
#include "model.h"

void model_set_colour(void *model, unsigned int colour)
{
    FxMaterialData data;
    unsigned int g = (colour & 0xff00) >> 8;
    unsigned int b = (colour >> 16) & 0xff;

    data.colour[0] = colour;
    data.colour[1] = g;
    data.colour[2] = b;
    data.colour[3] = colour >> 24;
    RpClumpForAllAtomics(model, model_set_colour_cb, &data);
}
