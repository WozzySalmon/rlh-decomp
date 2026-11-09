/* bolt_pipeline_build 0x185bd0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Builds the bolt render node and, when that worked, the pipeline over it (with the default instance), stores the pipeline in the pool and returns whether the pool has one (verified). */
#include "bolt.h"

int bolt_pipeline_build(void)
{
    void *node = bolt_render_node_create();

    if (node != 0)
        bolt_pool.pipeline = bolt_pipeline_create_with_default_instance(node);
    return bolt_pool.pipeline != 0;
}
