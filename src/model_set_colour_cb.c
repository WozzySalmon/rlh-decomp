/* model_set_colour_cb 0x1c2748: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * RpClumpForAllAtomics callback of model_set_colour: sets the 4 colour bytes (data->colour, at data +4) of an atomic that has geometry; returns the atomic (verified from the words). */
#include "model.h"

void *model_set_colour_cb(void *atomic, FxMaterialData *data)
{
    if (ATOMIC_GEOMETRY(atomic))
        fx_material_set_colour(atomic, data->colour[0], data->colour[1], data->colour[2], data->colour[3]);
    return atomic;
}
