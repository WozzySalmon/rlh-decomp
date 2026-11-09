/* static_pipeline_create 0x183928: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Builds the static overlay's pipeline: when static_pipeline_build gives a node, wraps it with a default instance and keeps the result in static_overlay_pipeline. Returns 1 when it exists, else 0 (verified from the words; roles inferred). */
#include "overlay.h"

int static_pipeline_create(void)
{
    void *node = static_pipeline_build();

    if (node != 0) {
        static_overlay_pipeline = static_pipeline_create_with_default_instance(node);
        if (static_overlay_pipeline != 0)
            return 1;
    }
    return 0;
}
