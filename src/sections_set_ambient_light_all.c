/* sections_set_ambient_light_all 0x1e8918: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Calls section_set_ambient_light with `swap`, colour 0 and intensity 0.0 on the world of every section slot 0..29
 * that has one, then on the base world's slot (31, WORLD_BASE) (verified: disassembly; roles inferred). */
#include "light.h"
#include "world.h"

void sections_set_ambient_light_all(int swap)
{
    int i;

    for (i = 0; i < WORLD_SECTIONS; i++) {
        if (world_sections[i].world)
            section_set_ambient_light(world_sections[i].world, swap, 0, 0.0f);
    }
    if (world_sections[WORLD_BASE].world)
        section_set_ambient_light(world_sections[WORLD_BASE].world, swap, 0, 0.0f);
}
