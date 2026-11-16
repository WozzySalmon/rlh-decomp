/* world_lights_for_atomic 0x128f48: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * change decomp-permuter found (2026-11-13; research/permuter/tries/world_lights_for_atomic.c)).
 * Adds each of the four light slots' lights (or the temporary UI light, in each of the five rounds, when one is
 * set) and then the extra world light to the VU buffer for an atomic about to be drawn. */
#include "light.h"
#include "ui_draw.h"
#include "renderware.h"

void world_lights_for_atomic(RwMatrix *inverse, void *sphere, float scale, float inverse_scale)
{
    int i;
    RwMatrix *matrix;
    void *light;

    for (i = 0; i < 5; i++) {
        light = ui_light;
        if (!light) {
            if (i < 4)
                light = actor_light_slots[i].light;
            else
                light = extra_world_light;
        }
        matrix = inverse;   /* nudge: the matrix passed through a variable, as the original does */
        if (light)
            rw_sky2_sector_add_light_to_vu_buffer(light, matrix, scale, inverse_scale, sphere);
    }
}
