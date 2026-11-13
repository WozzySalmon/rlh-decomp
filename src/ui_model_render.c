/* ui_model_render 0x1cfea8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Draws an interface model's clump: keeps RenderWare's current world and, while `a2` is set,
 * points it at the base world (section 31's); when it is given a matrix, copies that matrix into a local one, puts it
 * into the clump's frame and renders the clump; then, while `a2` is set, puts the current world back (verified from the
 * words: the save itself is unconditional, as the original's delay slot shows; the argument's and the swap's roles are
 * inferred from the menus' calls and from ui_camera_begin/hud_end). */
#include "ui_draw.h"
#include "model_instance.h"
#include "world.h"

void ui_model_render(void *matrix, void *clump, int a2)
{
    /* 0x3dd000: the engine instance, whose +4 word is RenderWare's current world (ui_draw.h's current_world). The
     * original builds this base once, so the file reads it through the first word's address. */
    char *engine = (char *)&render_camera;
    RwMatrix local;
    void *saved = *(void **)(engine + 4);

    if (a2)
        *(void **)(engine + 4) = world_sections[WORLD_BASE].world;
    if (matrix) {
        frame_assign_matrix(&local, matrix);
        RwFrameTransform(*(void **)((char *)clump + 4), &local, 0);
    }
    RpClumpRender(clump);
    if (a2)
        *(void **)(engine + 4) = saved;
}
