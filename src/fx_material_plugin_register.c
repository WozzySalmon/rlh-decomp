/* fx_material_plugin_register 0x180440: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Registers the effects material plugin (id 0x31489fa, 8 bytes, constructor fx_material_plugin_ctor, destructor fx_material_plugin_dtor, no copy) and keeps the data offset it returns (verified from the words). */

/* This file defines fx_material_plugin_offset (gp-relative, stored here): its OWN under renderware.h's name. */
#include "renderware.h"

OWN(0x410070, int fx_material_plugin_offset);

int fx_material_plugin_register(void)
{
    fx_material_plugin_offset = RpAtomicRegisterPlugin(8, 0x31489fa, fx_material_plugin_ctor, fx_material_plugin_dtor, 0);
    return fx_material_plugin_offset;
}
