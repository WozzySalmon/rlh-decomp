/* hud_scope_alt_models_draw 0x1714a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * one-time setup for the alternate scope HUD: walks the atomics of the alternate scope model (record 375)
 * and keeps in scope_alt_shaft the one whose first material is named "HUDshaft" (verified from the words; role inferred). */
#include "hud.h"
#include "ui_draw.h"
#include "model.h"
#include "renderware.h"
#include "system.h"

void hud_scope_alt_models_draw(void)
{
    void *clump = MODEL_CLUMP(375);
    int index = 0;
    unsigned char *atomic;

    while ((atomic = model_atomic_at(clump, index++)) != 0) {
        void *material = rw_material_list_get_material((void *)&((RpGeometry *)ATOMIC_GEOMETRY(atomic))->materials, 0);

        if (strcasecmp(model_name_get(material), "HUDshaft") == 0)
            scope_alt_shaft = atomic;
    }
}
