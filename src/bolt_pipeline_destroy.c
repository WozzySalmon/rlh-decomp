/* bolt_pipeline_destroy 0x185c18: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Destroys the bolt pipeline if there is one and clears the handle (verified). */
#include "bolt.h"

void bolt_pipeline_destroy(void)
{
    if (bolt_pool.pipeline != 0) {
        RxPipelineDestroy(bolt_pool.pipeline);
        bolt_pool.pipeline = 0;
    }
}
