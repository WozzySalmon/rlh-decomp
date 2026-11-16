/* matanim_material_match_texture_cb 0x150280: byte for byte the original's (match_check.py: MATCH, 2026-11-10,
 * adopted).
 * RpWorldForAllMaterials callback: when the material's texture name equals the sought name, records the material
 * in the search record; always returns the material. */
#include "matanim.h"
#include "model.h"
#include "system.h"

void *matanim_material_match_texture_cb(void *material, MatanimSearch *search)
{
    char *name = model_name_get(material);

    if (name && search->name && strcasecmp(name, search->name) == 0) {
        search->material = material;
        search->found = 1;
    }
    return material;
}
