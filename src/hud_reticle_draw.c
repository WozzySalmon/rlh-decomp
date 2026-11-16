/* hud_reticle_draw 0x172590: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the file declares
 * hud_reticle_frame, hud_reticle_closed and hud_reticle_clip_started OWN, and reads x and y through the one record
 * at 0x41dfc0 (RETICLE)).
 * The lock-on reticle, only when hud_reticle_set was called in the last two updates: the reticle model
 * (363) on its base matrix moved to the projected screen position, then (starting its clip, 167, the first time) its pose from the
 * closed fraction (verified from the disassembly). */
#include "ui_draw.h"
#include "screen.h"

/* x and y are one record at 0x41dfc0 (verified: one lui base, y read at +4) */
#define RETICLE (*(RwV3d *)&hud_reticle_x)

OWN(0x40fe78, unsigned int hud_reticle_frame);   /* hud.h names it; the original reaches it gp-relative, so it is this file's own */
OWN(0x40fe7c, float hud_reticle_closed);        /* hud.h names it */
OWN(0x40fe84, int hud_reticle_clip_started);    /* hud.h names it */

void hud_reticle_draw(void)
{
    RwMatrix place;

    if (update_counter - hud_reticle_frame >= 2)
        return;
    matrix_copy(&place, &hud_reticle_matrix);
    place.pos.x = RETICLE.x * 0.114099994f + -0.058f;
    place.pos.y = RETICLE.y * -0.081f + 0.0405f;
    place.pos.z = -0.1f;
    ui_model_render(&place, MODEL_CLUMP(363), 1);
    if (hud_reticle_clip_started == 0) {
        anim_set_clip(&menu_model(363)->anim, 167, 1);
        hud_reticle_clip_started = 1;
    }
    anim_reticle_pose(hud_reticle_closed, menu_model(363), 1);
}
