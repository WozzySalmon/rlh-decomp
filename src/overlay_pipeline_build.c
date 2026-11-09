/* overlay_pipeline_build 0x184fd8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Builds the shield-flash overlay's pipeline: its render node, then the instance node around it, kept in overlay_pipeline. Returns 0 when the pipeline exists, else 1 (verified from the words; roles inferred). */
#include "overlay.h"

int overlay_pipeline_build(void)
{
    void *node = overlay_render_node_create();

    if (node != 0) {
        overlay_pipeline = overlay_instance_node_create(node);
        if (overlay_pipeline != 0)
            return 0;
    }
    return 1;
}
