/* fx_material_set_alpha_value 0x17f488: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * stores the float in the first word of a material's effects plugin data, when there is a material (verified from
 * the words; role inferred). */
#include "renderware.h"

void fx_material_set_alpha_value(void *material, float alpha)
{
    if (material != 0)
        *(float *)fx_material_plugin_data(material) = alpha;
}
