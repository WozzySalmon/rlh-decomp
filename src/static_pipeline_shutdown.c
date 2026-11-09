/* static_pipeline_shutdown 0x1839c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Destroys the static overlay's pipeline; returns 0 (verified from the words). */
#include "overlay.h"

int static_pipeline_shutdown(void)
{
    static_pipeline_destroy();
    return 0;
}
