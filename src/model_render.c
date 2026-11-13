/* model_render 0x1cfe18: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Draws a model's clump: keeps RenderWare's current world and, while `a2` is set, points it at
 * the base world (section 31's); when it is given a matrix, puts that matrix into the clump's frame and resets the
 * animation's skins; renders the clump; then, while `a2` is set, puts the current world back (verified from the words:
 * the save itself is unconditional, as the original's delay slot shows; the argument's and the swap's roles are
 * inferred from actor_draw's call and from ui_camera_begin/hud_end). */
#include "model.h"
#include "model_instance.h"
#include "world.h"

void model_render(RwMatrix *matrix, void *model, int a2)
{
    /* 0x3dd000: the engine instance, whose +4 word is RenderWare's current world (ui_draw.h's current_world). The
     * original builds this base once, so the file reads it through the first word's address. */
    char *engine = (char *)&render_camera;
    void *saved = *(void **)(engine + 4);

    if (a2)
        *(void **)(engine + 4) = world_sections[WORLD_BASE].world;
    if (matrix) {
        RwFrameTransform(*(void **)((char *)model + 4), matrix, 0);
        anim_reset_skins(model);
    }
    RpClumpRender(model);
    if (a2)
        *(void **)(engine + 4) = saved;
}
