/* world_lights_create 0x129008: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the
 * walker's byte offset is written i * step + 4 with a block-local step = 24, which keeps its product apart from
 * the slot index's i * 24 and gives the original's mtlo/madd).
 * The walker's byte offset is written `i * step + 4` with a block-local `int step = 24`, and the slot's byte
 * offsets keep the constant `i * 24`. cc1 then treats the two products as different values, and that is what
 * gives the loop's light pointer the original's `mtlo`/`madd` (the base+4 address in v1, then the `li 24` that
 * reuses v1 for the madd); with one `i * 24` for both, cse merges the products and the mtlo/madd disappears.
 * When the base world is loaded, makes the four light slots' frame and four RenderWare lights (point 0x80, spot 0x81,
 * soft spot 0x82, directional 1), frames each light and clears its flags byte, and clears the slot's current light
 * (verified: disassembly). */
#include "light.h"

void world_lights_create(void)
{
    int next;
    int i, j;
    void **light;
    void *frame;
    void *pt;

    if (world_sections[WORLD_BASE].world != 0) {
        int step = 24;
        char *base = (char *)actor_light_slots;
        char *lights = base + 4;     /* &actor_light_slots[0].point */
        for (i = 0; i < 4; i = next) {
            next = i + 1;
            frame = RwFrameCreate();
            light = (void **)((char *)actor_light_slots + i * step + 4);   /* &actor_light_slots[i].point */
            actor_light_slots[i].frame = frame;
            pt = RpLightCreate(0x80);
            *(void **)(lights + i * 24) = pt;                            /* actor_light_slots[i].point */
            actor_light_slots[i].spot = RpLightCreate(0x81);
            actor_light_slots[i].soft_spot = RpLightCreate(0x82);
            actor_light_slots[i].directional = RpLightCreate(1);
            for (j = 3; j >= 0; j--) {
                rw_object_set_frame(*light, actor_light_slots[i].frame);
                ((RwObject *)*light)->flags = 0;
                light++;
            }
            *(void **)(base + i * 24) = 0;                               /* actor_light_slots[i].light */
        }
    }
}
