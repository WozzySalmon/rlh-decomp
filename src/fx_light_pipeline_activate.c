/* fx_light_pipeline_activate 0x189c78: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Makes the lit-geometry pipeline (fx_light_pipeline_ensure) and installs it
 * as the immediate-mode 3D pipeline of type 3 (verified from the words; the type is the literal 3).
 * The pipeline global is reached gp-relative here (`lw a0,-28300(gp)`), so this file owns it; fx_light_pipeline_ensure
 * creates it and stores it there (verified from that function's words; its name is inferred). */
#include "fx_light.h"

OWN(0x4100e4, void *fx_light_pipeline);   /* the lit-geometry render pipeline, created once by fx_light_pipeline_ensure */

void fx_light_pipeline_activate(void)
{
    fx_light_pipeline_ensure();
    RwIm3DSetRenderPipeline(fx_light_pipeline, 3);
}
