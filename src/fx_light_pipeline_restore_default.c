/* fx_light_pipeline_restore_default 0x189ca0: byte for byte the original's (match_check.py: MATCH, 2026-11-12,
 * written).
 * Puts back the library's own immediate-mode 3D pipeline for type 3,
 * undoing fx_light_pipeline_activate: the pipeline comes from rwsky_get_default_pipeline_for_type(3) (verified from
 * the words; that the returned word is the pipeline for the type is inferred from its role here). */
#include "fx_light.h"

void fx_light_pipeline_restore_default(void)
{
    RwIm3DSetRenderPipeline(rwsky_get_default_pipeline_for_type(3), 3);
}
