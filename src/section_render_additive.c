/* section_render_additive 0x1e9448: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Draws section `section`'s world in the additive pass. Marks the section drawn
 * (SECTION_DRAWN), ends the view update, adds the game view to the world, begins the view update, stores 2 in the world's
 * word at +12 (open: the field's role), draws the world (atomic_render_additive) and removes the view again
 * (verified: disassembly). */
#include "world.h"
#include "camera.h"
#include "renderware.h"
#include "path.h"

void section_render_additive(int section)
{
    void *world = world_sections[section].world;

    world_sections[section].flags |= SECTION_DRAWN;
    view_end_update();
    RpWorldAddCamera(world, game_view);
    view_begin_update();
    OFS(world, int, 12) = 2;
    atomic_render_additive(world);
    RpWorldRemoveCamera(world, game_view);
}
