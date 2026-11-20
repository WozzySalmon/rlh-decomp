/* world_lights_destroy 0x129150: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 50 words, original 50;
 * the loop test's result is in v0 where the original has v1; 2026-11-20: was a forced match, its register pin
 * dropped by the owner's rule of 2026-11-19; the for, do and goto forms of the loop don't change it).
 * When the base world is loaded, destroys the four slots' lights and frames (verified).
 * The two slot arrays are addressed through char pointers (base + 4, base + 20) and the
 * four-light run is walked with a pointer, as the original's four separate addius show;
 * `stride` and `next` are the original's own induction variables (two 24s, i+1 kept in a
 * register). */
#include "light.h"

void world_lights_destroy(void)
{
    int i, j, stride, next;
    void **light;

    if (world_sections[WORLD_BASE].world != 0) {
        char *base = (char *)actor_light_slots;
        char *frame = base + 20;
        char *lights = base + 4;

        for (i = 0, stride = 24; i < 4; i = next) {
            next = i + 1;
            light = (void **)(lights + i * 24);
            for (j = 3; j >= 0; j--) {
                RpLightDestroy(*light);
                light++;
            }
            RwFrameDestroy(*(void **)(frame + i * stride));
        }
    }
}
