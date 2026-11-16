/* world_lights_create 0x129008: UNCHECKED (match_check.py: NO MATCH, 63 words differ, ours 80 words, original 82;
 * the original builds the loop's light pointer with a multiply-accumulate (mtlo/madd) and keeps three constants in
 * registers; ours schedules the pointers differently).
 * When the base world is loaded, makes the four light slots' frame and four RenderWare lights (point 0x80, spot 0x81,
 * soft spot 0x82, directional 1), frames each light and clears its flags byte, and clears the slot's current light
 * (verified: disassembly). */
#include "light.h"

void world_lights_create(void)
{
    int i, j;
    void **light;

    if (world_sections[WORLD_BASE].world != 0) {
        for (i = 0; i < 4; i++) {
                        actor_light_slots[i].frame = RwFrameCreate();
            actor_light_slots[i].point = RpLightCreate(0x80);
            actor_light_slots[i].spot = RpLightCreate(0x81);
            actor_light_slots[i].soft_spot = RpLightCreate(0x82);
            actor_light_slots[i].directional = RpLightCreate(1);
            light = (void **)((char *)actor_light_slots + i * 24 + 4);
            for (j = 3; j >= 0; j--) {
                rw_object_set_frame(*light, actor_light_slots[i].frame);
                ((RwObject *)*light)->flags = 0;
                light++;
            }
            actor_light_slots[i].light = 0;
        }
    }
}
