/* fx_material_plugin_data 0x1804d8: the address of a material's effects plugin data (the material plus the registered plugin offset). */
#include "renderware.h"

void *fx_material_plugin_data(void *material)
{
    return (char *)material + fx_material_plugin_offset;
}
