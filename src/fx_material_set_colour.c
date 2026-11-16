/* fx_material_set_colour 0x17f4b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * stores four colour bytes (red, green, blue, alpha) in a material's effects plugin data, when there is a material
 * (verified from the words; roles inferred). */
#include "renderware.h"

void fx_material_set_colour(void *material, unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
{
    FxMaterialData *data;

    if (material != 0) {
        data = (FxMaterialData *)fx_material_plugin_data(material);
        data->colour[0] = red;
        data->colour[1] = green;
        data->colour[2] = blue;
        data->colour[3] = alpha;
    }
}
