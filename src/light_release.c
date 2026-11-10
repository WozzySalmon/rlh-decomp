/* light_release 0x1285a0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Takes the light's RenderWare light out of its
 * world section (if that is loaded), destroys it and its frame, and stops
 * its looping sound. */
#include "light.h"

void light_release(Actor *actor)
{
    LightData *d = (LightData *)((char *)actor + 0x168);

    if (d->world_light) {
        if (world_sections[d->section].loaded)
            RpWorldRemoveLight(world_sections[d->section].world, d->world_light);
        RwFrameDestroy(((RwObject *)d->world_light)->parent);
        RpLightDestroy(d->world_light);
        d->world_light = 0;
    }
    if (d->sound_handle) {
        actor_sound_stop(d->sound_handle, 0.0f);
        d->sound_handle = 0;
    }
}
