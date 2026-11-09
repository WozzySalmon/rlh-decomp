/* fx_static_pipeline_create 0x1815b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Builds the growth effect's pipeline with fx_static_pipeline_make, keeps it in fx_static_pipeline and returns 1 when it could not be made, else 0 (verified from the words; roles inferred). */
#include "fx_static.h"

OWN(0x41007c, void *fx_static_pipeline);   /* the growth effect's pipeline (verified use; role inferred) */

int fx_static_pipeline_create(void)
{
    void *pipeline = fx_static_pipeline_make();

    fx_static_pipeline = pipeline;
    return pipeline == 0;
}
