/* fx_light_slots_apply 0x188fb8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written;
 * rw_sky2_sector_add_light_to_vu_buffer's arguments in the original's order (batch w18)).
 * For an atomic about to be drawn, submits each of the four light slots' lights to the
 * VU buffer, or the temporary UI light in place of them all while one is set (inferred: the walk of
 * world_lights_for_atomic without its extra fifth light). The slots and their +0 light are verified in light.h.
 * `drawn` is a local of its own because the light test written as `if (light)` makes GCC 2.9 a branch-likely with the
 * loop's step in its delay slot; the original tests a plain boolean (verified: the words match with it). The call's
 * argument order is rw_sky2_sector_add_light_to_vu_buffer's prototype's, which the original's argument moves show:
 * scale and inverse_scale before the sphere (verified). */
#include "light.h"
#include "ui_draw.h"
#include "renderware.h"

void fx_light_slots_apply(RwMatrix *inverse, void *sphere, float scale, float inverse_scale)
{
    int i;
    void *light;
    int drawn;

    for (i = 0; i < 4; i++) {
        light = ui_light;
        if (!light) {
            if (i < 4)
                light = actor_light_slots[i].light;
            else
                light = extra_world_light;
        }
        drawn = light != 0;
        if (drawn)
            rw_sky2_sector_add_light_to_vu_buffer(light, inverse, scale, inverse_scale, sphere);
    }
}
