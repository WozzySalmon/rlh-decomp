/* world_lights_destroy 0x129150: UNCHECKED (match_check.py: NO MATCH, 48 words differ, ours 47 words, original 50; the original keeps two registers holding 24 and two constant slot addresses; ours shares one 24 and derives the second address from the first).
 * When the base world is loaded, destroys the four slots' lights and frames (verified). */
#include "light.h"

void world_lights_destroy(void)
{
    int i, j;
    void **light;

    if (world_sections[WORLD_BASE].world != 0) {
        for (i = 0; i < 4; i++) {
            light = &actor_light_slots[i].point;
            for (j = 3; j >= 0; j--) {
                RpLightDestroy(*light);
                light++;
            }
            RwFrameDestroy(actor_light_slots[i].frame);
        }
    }
}
