/* static_pipeline_destroy 0x183970: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Destroys the static overlay's pipeline if it exists and clears the handle (verified from the words). */
#include "overlay.h"

void static_pipeline_destroy(void)
{
    if (static_overlay_pipeline != 0) {
        RxPipelineDestroy(static_overlay_pipeline);
        static_overlay_pipeline = 0;
    }
}
