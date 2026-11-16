/* fx_pipelines_destroy 0x17f390: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * destroys the effects pipeline and the skinned effects pipeline when they exist and forgets them; returns 0
 * (verified from the words). */
#include "renderware.h"

OWN(0x410044, void *fx_pipeline);            /* the effects material pipeline (verified use; role inferred) */
OWN(0x410048, void *fx_skinned_pipeline);    /* the skinned effects pipeline (verified use; role inferred) */

int fx_pipelines_destroy(void)
{
    if (fx_pipeline != 0) {
        RxPipelineDestroy(fx_pipeline);
        fx_pipeline = 0;
    }
    if (fx_skinned_pipeline != 0) {
        RxPipelineDestroy(fx_skinned_pipeline);
        fx_skinned_pipeline = 0;
    }
    return 0;
}
