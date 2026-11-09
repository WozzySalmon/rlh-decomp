/* overlay_pipeline_shutdown 0x183c50: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Destroys the shield-flash overlay's pipeline; returns 0 (verified from the words). */
#include "overlay.h"

int overlay_pipeline_shutdown(void)
{
    overlay_pipeline_destroy();
    return 0;
}
