/* world_lights_create 0x129008: UNCHECKED (match_check.py: NO MATCH, 7 words differ, ours 82 words, original 82;
 * from batch r1487. Everything from +0x80 on is the original's. Left: the order of one block, +0x58..+0x80, the
 * same 11 instructions: the original schedules both address constants, the `mtlo` and the `li 24` before the
 * `madd`, then the `mult`; ours schedules the `mult` (higher priority) first, so the `mtlo` constant is in a1
 * where the original has v1).
 * The stride 24 is pinned to $3 through an identity asm that also takes `i`, so CSE does not merge the walker's
 * product with the slot index's: that is what keeps the original's mtlo/madd. The slot is reached through byte
 * offsets for the same reason (written as actor_light_slots[i].point or .light, GCC merges the products).
 * When the base world is loaded, makes the four light slots' frame and four RenderWare lights (point 0x80, spot 0x81,
 * soft spot 0x82, directional 1), frames each light and clears its flags byte, and clears the slot's current light
 * (verified: disassembly). */
#include "light.h"

void world_lights_create(void)
{
    register int next asm("$21");   /* nudge: the original keeps i + 1 in s5 */
    int i, j;
    register int w asm("$3");       /* nudge: the stride, sizeof(LightSlot) */
    void **light;
    void *frame;
    void *pt;

    if (world_sections[WORLD_BASE].world != 0) {
        char *base = (char *)actor_light_slots;
        char *lights = base + 4;     /* &actor_light_slots[0].point */
        for (i = 0; i < 4; i = next) {
            next = i + 1;
            frame = RwFrameCreate();
            w = 24;
            asm("" ::: "memory");
            asm("" : "=r"(w) : "0"(w), "r"(i));
            light = (void **)((char *)actor_light_slots + 4 + i * w);   /* &actor_light_slots[i].point */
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
