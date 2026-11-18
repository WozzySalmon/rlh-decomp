/* section_remove_lights 0x1e8d98: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Removes and destroys every light of section `section`'s world. Each pass clears the
 * cached found light and asks RpWorldForAllLights for the first light of any kind (light_find_any_cb stops at it and
 * stores it); when one is found it removes it from the world, destroys its frame (the object's parent) when it has
 * one, destroys the light, and forgets the fifth world light when that was this one; it stops when a pass finds
 * none (verified: disassembly). */
#include "light.h"
#include "world.h"

OWN(0x410954, void *extra_world_light);

void section_remove_lights(int section)
{
    void *world = world_sections[section].world;
    void *frame;

    do {
        found_ambient_light = 0;
        RpWorldForAllLights(world, light_find_any_cb, 0);
        if (found_ambient_light) {
            RpWorldRemoveLight(world, found_ambient_light);
            frame = ((RwObject *)found_ambient_light)->parent;
            if (frame)
                RwFrameDestroy(frame);
            RpLightDestroy(found_ambient_light);
            if (found_ambient_light == extra_world_light)
                extra_world_light = 0;
        }
    } while (found_ambient_light);
}

/* clump_find_any_cb 0x1e8e50 (no export entry: in section_remove_lights' range): RpWorldForAllClumps callback:
 * keeps the first clump in found_section_clump and stops the walk (verified from the words). */
void *clump_find_any_cb(void *clump, void *data)
{
    found_section_clump = clump;
    return 0;
}
