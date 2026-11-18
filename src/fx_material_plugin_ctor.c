/* fx_material_plugin_ctor 0x180480: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the file's
 * own gp-relative offset (OWN under renderware.h's name), and the colour bytes stored in the original's order
 * 0-3).
 * Constructor of the effects material plugin: when the plugin is registered, clears its word and sets its four
 * colour bytes to 0x80; returns the material. */
#include "renderware.h"

/* This file reaches fx_material_plugin_offset gp-relative: its OWN under renderware.h's name. */
OWN(0x410070, int fx_material_plugin_offset);

void *fx_material_plugin_ctor(void *material)
{
    if (fx_material_plugin_offset > 0) {
        FxMaterialData *data = (FxMaterialData *)fx_material_plugin_data(material);
        data->word = 0;
        data->colour[0] = 0x80;
        data->colour[1] = 0x80;
        data->colour[2] = 0x80;
        data->colour[3] = 0x80;
    }
    return material;
}

/* fx_material_plugin_dtor 0x1804d0 (no export entry: in fx_material_plugin_ctor's range): the plugin's
 * destructor; returns the material and frees nothing (verified). */
void *fx_material_plugin_dtor(void *material)
{
    return material;
}
