/* particle_pipeline_destroy 0x152f30: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Destroys the particle pipeline if there is one, and clears the handle either way (verified). */
#include "effect.h"

OWN(0x40f970, void *particle_pipeline);   /* effect.h names it */

void particle_pipeline_destroy(void)
{
    if (particle_pipeline != 0)
        RxPipelineDestroy(particle_pipeline);
    particle_pipeline = 0;
}
