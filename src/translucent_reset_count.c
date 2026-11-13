/* translucent_reset_count 0x18a690: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Clears a world's translucent effect chain, so that this frame's effects_bucket_by_section starts the section's
 * chain over (verified: the store at the plugin data's +0x04, and the push of that same field there). The caller
 * world_draw_translucent walks the sections and passes the loaded section's world (WorldSection +0x64) for each
 * (verified); the chain's role is inferred from effect_depth_sort, which walks it through
 * EffectInstance.sort_next. */
#include "engine_init.h"
#include "bsp.h"

void translucent_reset_count(void *world)
{
    TranslucentTree *data = (TranslucentTree *)fx_geometry_plugin_data(world);

    if (data != 0)
        data->effects = 0;
}
