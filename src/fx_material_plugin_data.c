/* fx_material_plugin_data 0x1804d8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own
 * gp-relative globals declared OWN (own_fix.py)).
 * The address of a material's effects plugin data (the material plus the registered plugin offset). */
#include "renderware.h"
OWN(0x410070, int fx_material_plugin_offset);   /* reached gp-relative in the original (own_fix.py) */

void *fx_material_plugin_data(void *material)
{
    return (char *)material + fx_material_plugin_offset;
}
