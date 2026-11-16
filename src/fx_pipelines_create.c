/* fx_pipelines_create 0x17f348: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * builds the effects pipeline and the skinned effects pipeline and keeps them; if either is missing destroys both
 * and returns 1, else 0 (verified from the words). */
#include "renderware.h"

OWN(0x410044, void *fx_pipeline);            /* the effects material pipeline (verified use; role inferred) */
OWN(0x410048, void *fx_skinned_pipeline);    /* the skinned effects pipeline (verified use; role inferred) */

int fx_pipelines_create(void)
{
    fx_pipeline = fx_pipeline_create();
    fx_skinned_pipeline = fx_skinned_pipeline_build();
    if (fx_pipeline == 0 || fx_skinned_pipeline == 0) {
        fx_pipelines_destroy();
        return 1;
    }
    return 0;
}
