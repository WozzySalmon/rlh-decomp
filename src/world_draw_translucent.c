/* world_draw_translucent 0x1e9a98: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * The world's translucent draw. Clears every section's portal-drawn flag and, for
 * each section with a world, its translucent effect chain (translucent_reset_count); buckets the effects by section;
 * sets the two blend functions, cull mode and depth write; draws the camera's section and, through the portals,
 * its neighbours (sections_draw_portals); then puts culling and depth writing back (verified: the words). */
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
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    sections_draw_portals(camera_section(&game_camera));
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
}
