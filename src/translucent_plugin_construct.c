/* translucent_plugin_construct 0x18a3f8: byte for byte the original's (match_check.py: MATCH, 2026-11-12,
 * written).
 * When the translucent plugin is registered, zeroes the tree pointer and the
 * count of the world section's plugin data, then returns the object (verified from the words; roles inferred). */
#include "engine_init.h"
#include "bsp.h"

/* This file reaches the plugin offset gp-relative: its OWN under the register file's name. */
OWN(0x4100d8, int translucent_plugin_offset);

void *translucent_plugin_construct(void *object, int offset, int size)
{
    if (translucent_plugin_offset > 0) {
        TranslucentTree *data = (TranslucentTree *)fx_geometry_plugin_data(object);

        data->root = 0;
        data->effects = 0;
    }
    return object;
}
