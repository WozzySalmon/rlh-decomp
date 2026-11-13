/* world_lights_for_atomic 0x128f48: adds each of the four light slots' lights (or the temporary UI light, in each of the five rounds, when one is set) and then the extra world light to the VU buffer for an atomic about to be drawn. */
#include "light.h"
#include "ui_draw.h"
#include "renderware.h"

void world_lights_for_atomic(RwMatrix *inverse, void *sphere, float scale, float inverse_scale)
{
    int i;
    void *light;

    for (i = 0; i < 5; i++) {
        light = ui_light;
        if (!light) {
            if (i < 4)
                light = actor_light_slots[i].light;
            else
                light = extra_world_light;
        }
        if (light)
            rw_sky2_sector_add_light_to_vu_buffer(light, inverse, scale, inverse_scale, sphere);
    }
}
