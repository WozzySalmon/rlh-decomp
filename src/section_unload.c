/* section_unload 0x1e8ee8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Unloads section `section`. When it has a world: releases the section's material animation table,
 * tells every actor of kind 17 (message 94, with the section number's address as data) unless the game state is 6, removes
 * the world's clumps and lights, destroys the world, resets the slot (no world, not loaded, flags SECTION_UNNEEDED), clears
 * the collision world and the base world's pointer when this was the collision world, and logs it (verified: disassembly;
 * what message 94 and kind 17 mean: open). */
#include "world.h"
#include "actor_kind.h"
#include "light.h"
#include "collision.h"
#include "matanim.h"
#include "actor_update.h"
#include "screen.h"
#include "system.h"
#include "renderware.h"

OWN(0x410950, void *collision_world);

void section_unload(int section)
{
    void *world = world_sections[section].world;

    if (world) {
        matanim_section_table_release(section);
        if (game_state != 6)
            send_to_kind(0, 94, (int)&section, KIND_LIGHT, 0);
        section_remove_clumps(section);
        section_remove_lights(section);
        RpWorldDestroy(world);
        world_sections[section].world = 0;
        world_sections[section].loaded = 0;
        world_sections[section].flags = SECTION_UNNEEDED;
        if (world == collision_world) {
            collision_world = 0;
            world_sections[WORLD_BASE].world = 0;
        }
        debug_printf("destroyed section %i\n", section);
    }
}
