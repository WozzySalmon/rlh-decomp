/* model_helper_atomic_add_to_box 0x1be6b0: byte for byte the original's (match_check.py: MATCH, 2026-11-10,
 * adopted).
 * Atomic callback: for a helper atomic, adds its world box's two corners to data->box (the first one starts the
 * box); returns the atomic so the walk goes on. */
#include "model.h"

void *model_helper_atomic_add_to_box(void *atomic, HelperBoxData *data)
{
    RwBBox box;

    if (model_is_helper_atomic(atomic, &box)) {
        if (data->empty == 1) {
            RwBBoxInitialize(data->box, &box.inf);
            data->empty = 0;
        } else {
            RwBBoxAddPoint(data->box, &box.inf);
        }
        RwBBoxAddPoint(data->box, &box.sup);
    }
    return atomic;
}
