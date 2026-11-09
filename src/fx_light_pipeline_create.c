/* fx_light_pipeline_create 0x189b58: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Creates the lit-geometry pipeline: builds the render node's pipeline (fx_light_pipeline_create_instance), then a second pipeline with the PS2 "all" fragment, locked and unlocked, whose node gets rwsky_light_pipeline_node_setup in callback slot 1 and the first pipeline as its inner pipeline. Returns the second pipeline, or 0 (destroying it) when locking or unlocking failed (verified from the words; roles inferred). The first pipeline is kept only through the inner-pipeline link. */
#include "fx_light.h"

void *fx_light_pipeline_create(void)
{
    void *inner = fx_light_pipeline_create_instance();
    void *pipeline = RxPipelineCreate();
    void *locked;
    void *node;
    RxNodeDefinition *definition;

    if (pipeline != 0) {
        locked = RxPipelineLock(pipeline);
        if (locked != 0) {
            definition = RxNodeDefinitionGetPS2All();
            locked = RxLockedPipeAddFragment(locked, 0, definition, 0);
            node = RxPipelineFindNodeByName(locked, definition->name, 0, 0);
            locked = RxLockedPipeUnlock(locked);
            if (locked != 0) {
                node = RxPipelineFindNodeByName(locked, definition->name, 0, 0);
                RxPipelineNodePS2AllSetCallBack(node, 1, rwsky_light_pipeline_node_setup);
                rwsky_ps2_all_set_inner_pipeline(node, inner);
                return pipeline;
            }
        }
        RxPipelineDestroy(pipeline);
    }
    return 0;
}
