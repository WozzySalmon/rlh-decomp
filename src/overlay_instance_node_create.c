/* overlay_instance_node_create 0x184d70: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Builds the shield-flash overlay's instance node around an inner pipeline: creates a pipeline (flag words 278 and 1), locks it, adds the PS2 "all" fragment, unlocks, finds the node, gives it overlay_node_instance as callback 1 and the argument as its inner pipeline. Returns the pipeline (verified from the words; roles inferred). */
#include "overlay.h"

void *overlay_instance_node_create(void *inner)
{
    RxPipelineHeader *pipeline;
    void *locked;
    void *node;
    RxNodeDefinition *definition;

    pipeline = RxPipelineCreate();
    pipeline->plugin_id = 278;
    pipeline->plugin_data = 1;
    locked = RxPipelineLock(pipeline);
    definition = RxNodeDefinitionGetPS2All();
    locked = RxLockedPipeAddFragment(locked, 0, definition, 0);
    RxPipelineFindNodeByName(locked, definition->name, 0, 0);
    locked = RxLockedPipeUnlock(locked);
    node = RxPipelineFindNodeByName(locked, definition->name, 0, 0);
    RxPipelineNodePS2AllSetCallBack(node, 1, overlay_node_instance);
    rwsky_ps2_all_set_inner_pipeline(node, inner);
    return locked;
}
