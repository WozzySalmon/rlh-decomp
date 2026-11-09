/* fx_skinned_pipeline_build 0x181578: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Builds the skinned effects pipeline: its render node, then (when that exists) the instance node wrapped around it. Returns the pipeline, or 0 (verified from the words). */
#include "renderware.h"

void *fx_skinned_pipeline_build(void)
{
    void *pipeline = 0;
    void *node = fx_skinned_render_node_create();

    if (node != 0)
        pipeline = fx_skinned_instance_node_create(node);
    return pipeline;
}
