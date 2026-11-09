/* fx_pipeline_create 0x1803f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Creates a RenderWare pipeline, locks it and hands it to fx_pipeline_build; returns the result, or 0 when either step gave nothing (verified from the words). */
#include "renderware.h"

void *fx_pipeline_create(void)
{
    void *pipeline = 0;
    void *created = RxPipelineCreate();

    if (created != 0) {
        pipeline = RxPipelineLock(created);
        if (pipeline != 0)
            pipeline = fx_pipeline_build(pipeline);
    }
    return pipeline;
}
