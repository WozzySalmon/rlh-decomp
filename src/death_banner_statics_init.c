/* death_banner_statics_init 0x169c98: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Static constructor: zeroes the banner panel's first two words (screen and queued; verified: disassembly). The
 * export's range also holds menu_model_add_material_cb (0x169cb0), written below. */
#include "screen.h"

void death_banner_statics_init(void)
{
    banner_panel.screen = 0;
    banner_panel.queued = 0;
}

/* menu_model_add_material_cb 0x169cb0 (no export entry: the export folds it into death_banner_statics_init's
 * range, so it is written here, right after it, and compared as part of it). RpGeometryForAllMaterials callback
 * for model_for_each_material: the material goes in the model's first free colour entry (of ten), and that
 * entry's three fade bytes start at the material colour's alpha (its byte 7); always returns the material, so
 * the walk goes on (verified from the words; role inferred). */
void *menu_model_add_material_cb(void *material, MenuModel *model)
{
    unsigned char *rgba = (unsigned char *)material + 4;   /* the material's colour (verified: byte 3 read) */
    int i = 0;

    do {
        if (model->colours[i].colour == 0) {
            unsigned char alpha;

            model->colours[i].colour = material;
            alpha = rgba[3];
            model->colours[i].fade_to = alpha;     /* this source order gives the original's store order */
            model->colours[i].current = alpha;
            model->colours[i].fade_from = alpha;
            break;
        }
    } while (++i < 10);
    return material;
}
