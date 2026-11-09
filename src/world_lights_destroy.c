/* world_lights_destroy 0x129150: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * When the base world is loaded, destroys the four slots' lights and frames (verified).
 * The two slot arrays are addressed through char pointers (base + 4, base + 20) and the
 * four-light run is walked with a pointer, as the original's four separate addius show;
 * `stride` and `next` are the original's own induction variables (two 24s, i+1 kept in a
 * register), and the loop test's result is pinned to v1: unpinned, GCC puts it in v0 and
 * the original reuses v1. */
#include "light.h"

void world_lights_destroy(void)
{
    int i, j, stride, next;
    register int in_range asm("$3");   /* pinned: the original's comparison result register (v1) */
    void **light;

    if (world_sections[WORLD_BASE].world != 0) {
        char *base = (char *)actor_light_slots;
        char *frame = base + 20;
        char *lights = base + 4;

        for (i = 0, stride = 24; (in_range = (i < 4)) != 0; i = next) {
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
