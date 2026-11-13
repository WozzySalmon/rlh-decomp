/* fx_light_pipeline_ensure 0x189c50: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Creates the lit-geometry render pipeline the first time it is
 * asked for and keeps it in this file's global; later calls change nothing (verified from the words). */
#include "fx_light.h"

OWN(0x4100e4, void *fx_light_pipeline);

void fx_light_pipeline_ensure(void)
{
    if (fx_light_pipeline == 0)
        fx_light_pipeline = fx_light_pipeline_create();
}
