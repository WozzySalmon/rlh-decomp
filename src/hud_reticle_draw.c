/* hud_reticle_draw 0x172590: the lock-on reticle, only when hud_reticle_set was called in the last two updates: the reticle model
 * (363) on its base matrix moved to the projected screen position, then (starting its clip, 167, the first time) its pose from the
 * closed fraction (verified from the disassembly). */
#include "ui_draw.h"
#include "screen.h"

void hud_reticle_draw(void)
{
    RwMatrix place;

    if (update_counter - hud_reticle_frame >= 2)
        return;
    matrix_copy(&place, &hud_reticle_matrix);
    place.pos.x = hud_reticle_x * 0.114099994f + -0.058f;
    place.pos.y = hud_reticle_y * -0.081f + 0.0405f;
    place.pos.z = -0.1f;
    ui_model_render(&place, MODEL_CLUMP(363), 1);
    if (hud_reticle_clip_started == 0) {
        anim_set_clip(&menu_model(363)->anim, 167, 1);
        hud_reticle_clip_started = 1;
    }
    anim_reticle_pose(hud_reticle_closed, menu_model(363), 1);
}
