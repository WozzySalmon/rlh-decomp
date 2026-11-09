/* world_pipeline_build 0x152898: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Builds the pipeline for world sectors: creates and locks a pipeline, adds the PS2 "all" fragment, unlocks, sets
 * its callbacks (slot 1 the sector cull and setup, slot 2 none) and installs world_matpipe_build's material
 * pipeline as its inner pipeline. Returns the pipeline, or 0 (destroying it) if any step fails (verified words;
 * roles inferred). */
#include "world.h"
#include "renderware.h"

void *world_pipeline_build(void)
{
    void *pipeline;
    void *locked;
    void *node;
    void *inner;
    RxNodeDefinition *definition;

    pipeline = RxPipelineCreate();
    if (pipeline != 0) {
        locked = RxPipelineLock(pipeline);
        if (locked != 0) {
            definition = RxNodeDefinitionGetPS2All();
            locked = RxLockedPipeUnlock(RxLockedPipeAddFragment(locked, 0, definition, 0));
            if (locked != 0) {
                node = RxPipelineFindNodeByName(locked, definition->name, 0, 0);
                RxPipelineNodePS2AllSetCallBack(node, 1, rw_sky2_world_sector_cull_and_setup);
                RxPipelineNodePS2AllSetCallBack(node, 2, 0);
                inner = world_matpipe_build();
                if (inner != 0) {
                    rwsky_ps2_all_set_inner_pipeline(node, inner);
                    return pipeline;
                }
            }
        }
        RxPipelineDestroy(pipeline);
    }
    return 0;
}
