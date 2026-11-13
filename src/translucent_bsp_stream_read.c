/* translucent_bsp_stream_read 0x188c60: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * When the world's translucent plugin has no tree yet, walks the world's
 * sectors with bsp_build_for_atomic, which has bsp_build_from_geometry build each sector's meshes into that tree
 * (inferred: the plugin's first word is the tree, bsp_build_from_geometry fills it). */
#include "bsp.h"
#include "engine_init.h"

void translucent_bsp_stream_read(void *world)
{
    TranslucentTree *tree = fx_geometry_plugin_data(world);
    BspBuild build;

    if (!tree->root) {
        build.tree = &tree->root;
        RpWorldForAllWorldSectors(world, bsp_build_for_atomic, &build);
    }
}
