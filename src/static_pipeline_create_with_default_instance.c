/* static_pipeline_create_with_default_instance 0x183838: byte for byte the original's (match_check.py: MATCH, 2026-11-08
 * ).
 * Creates a pipeline, locks it, adds the PS2 "all" node as a fragment, unlocks it, finds the node again, gives it the sky2 begin-instance callback in slot 1 and the argument as its inner pipeline; returns the pipeline, or destroys it and returns 0 on a failure (verified words; the argument's role is inferred). */
#include "overlay.h"
#include "renderware.h"

void *static_pipeline_create_with_default_instance(void *node)
{
    void *pipeline;
    void *locked;
    void *found;
    RxNodeDefinition *definition;

    pipeline = RxPipelineCreate();
    if (pipeline == 0)
        return 0;
    locked = RxPipelineLock(pipeline);
    if (locked != 0) {
        definition = RxNodeDefinitionGetPS2All();
        locked = RxLockedPipeAddFragment(locked, 0, definition, 0);
        RxPipelineFindNodeByName(locked, definition->name, 0, 0);
        locked = RxLockedPipeUnlock(locked);
        if (locked != 0) {
            found = RxPipelineFindNodeByName(locked, definition->name, 0, 0);
            RxPipelineNodePS2AllSetCallBack(found, 1, rw_sky2_pipeline_node_begin_instance);
            rwsky_ps2_all_set_inner_pipeline(found, node);
            return pipeline;
        }
    }
    RxPipelineDestroy(pipeline);
    return 0;
}
