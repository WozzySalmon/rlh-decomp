/* overlay_pipeline_init 0x183c30: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Builds the shield-flash overlay's pipeline; returns 0 (verified from the words; the build's result is dropped). */
#include "overlay.h"

int overlay_pipeline_init(void)
{
    overlay_pipeline_build();
    return 0;
}
