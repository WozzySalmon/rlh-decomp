/* fx_material_plugin_ctor 0x180480: constructor of the effects material plugin: when the plugin is registered, clears its word and sets its four colour bytes to 0x80; returns the material. */
#include "renderware.h"

void *fx_material_plugin_ctor(void *material)
{
    if (fx_material_plugin_offset > 0) {
        FxMaterialData *data = (FxMaterialData *)fx_material_plugin_data(material);
        data->word = 0;
        data->colour[3] = 0x80;
        data->colour[0] = 0x80;
        data->colour[1] = 0x80;
        data->colour[2] = 0x80;
    }
    return material;
}
