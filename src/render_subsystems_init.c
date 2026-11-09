/* render_subsystems_init 0x18a790: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Starts the render-side subsystems in order: the effects pipelines, the growth pipeline, the static and overlay pipelines, the bolt pool (400), then the capture camera from the three values a0 points at; on any failure the later ones are skipped and everything is torn down by render_subsystems_shutdown (even the ones not started), returning 1; otherwise 0 (verified from the words; roles inferred).
 * static_pipeline_init is called with three zero arguments, which it ignores (verified). */
#include "engine_init.h"
#include "renderware.h"
#include "fx_static.h"
#include "bolt.h"
#include "overlay.h"

int render_subsystems_init(int *capture_args)
{
    if (fx_pipelines_create() == 0
        && fx_static_pipeline_create() == 0
        && static_pipeline_init(0, 0, 0) == 0
        && overlay_pipeline_init() == 0
        && bolts_init_pool(400) == 0
        && capture_create(capture_args[0], capture_args[1], capture_args[2]) == 0)
        return 0;
    render_subsystems_shutdown();
    return 1;
}
