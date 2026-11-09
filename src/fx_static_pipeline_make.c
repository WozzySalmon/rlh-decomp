/* fx_static_pipeline_make 0x182f98: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Creates a pipeline and locks it; when that worked, builds the growth effect's node in it with fx_static_pipeline_build. Returns what that gives, or 0 (verified from the words; roles inferred). */
#include "fx_static.h"

void *fx_static_pipeline_make(void)
{
    void *locked = 0;
    void *pipeline = RxPipelineCreate();

    if (pipeline != 0) {
        locked = RxPipelineLock(pipeline);
        if (locked != 0)
            locked = fx_static_pipeline_build(locked);
    }
    return locked;
}
