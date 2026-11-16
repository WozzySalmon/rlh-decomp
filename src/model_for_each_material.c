/* model_for_each_material 0x169d00: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Runs menu_model_add_material_cb over every material of the model's
 * geometry (the atomic's +0x18, verified) with `data` (a menu model); returns 0 (verified). */
#include "screen.h"
#include "renderware.h"

void *model_for_each_material(struct RpAtomic *model, void *data)
{
    RpGeometryForAllMaterials(model->geometry, menu_model_add_material_cb, data);
    return 0;
}
