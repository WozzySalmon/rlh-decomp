/* world_draw_translucent 0x1e9a98: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * The world's translucent draw. Clears every section's portal-drawn flag and, for
 * each section with a world, its translucent effect chain (translucent_reset_count); buckets the effects by section;
 * sets render states 10, 11, 20 and 8; draws the camera's section and, through the portals, its neighbours
 * (sections_draw_portals); then sets states 20 and 8 back to 1 (verified: the words; state meanings open). */
#include "world.h"
#include "camera.h"
#include "engine_init.h"
#include "renderware.h"

void world_draw_translucent(void)
{
    int i;

    i = WORLD_SECTIONS - 1;
    do {
        /* the offset is added to the table's address (not the reverse), as the original's addu has it */
        WorldSection *s = (WorldSection *)(i * sizeof(WorldSection) + (int)world_sections);

        s->flags &= ~SECTION_PORTAL_DRAWN;
        if (s->world != 0)
            translucent_reset_count(s->world);
        i--;
    } while (i != -1);
    effects_bucket_by_section();
    RwRenderStateSet(10, 5);
    RwRenderStateSet(11, 6);
    RwRenderStateSet(20, 2);
    RwRenderStateSet(8, 0);
    sections_draw_portals(camera_section(&game_camera));
    RwRenderStateSet(20, 1);
    RwRenderStateSet(8, 1);
}
