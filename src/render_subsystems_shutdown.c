/* render_subsystems_shutdown 0x18a828: Shuts down the capture camera, the bolts, the overlay and static pipelines and
 * the effects pipelines, in the reverse of render_subsystems_init's order; returns 0 (verified from the words). */
#include "engine_init.h"
#include "renderware.h"
#include "bolt.h"
#include "overlay.h"

int render_subsystems_shutdown(void)
{
    capture_destroy();
    bolts_shutdown();
    overlay_pipeline_shutdown();
    static_pipeline_shutdown();
    fx_pipelines_destroy();
    return 0;
}
