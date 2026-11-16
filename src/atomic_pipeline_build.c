/* atomic_pipeline_build 0x152630: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * builds the render pipeline used for atomics: creates a pipeline, locks it, adds the PS2 "all" node as its only
 * fragment, unlocks it, and sets model_instance_setup as that node's callback (which 1); on any failure it
 * destroys the pipeline and returns 0 (verified from the words). */
#include "engine_init.h"
#include "model_instance.h"
#include "renderware.h"

void *atomic_pipeline_build(void)
{
    void *pipeline;
    void *locked;
    RxNodeDefinition *definition;

    pipeline = RxPipelineCreate();
    if (pipeline) {
        locked = RxPipelineLock(pipeline);
        if (locked) {
            definition = RxNodeDefinitionGetPS2All();
            locked = RxLockedPipeAddFragment(locked, 0, definition, 0);
            locked = RxLockedPipeUnlock(locked);
            if (locked) {
                RxPipelineNodePS2AllSetCallBack(RxPipelineFindNodeByName(locked, definition->name, 0, 0), 1, model_instance_setup);
                return locked;
            }
        }
        RxPipelineDestroy(pipeline);
    }
    return 0;
}
