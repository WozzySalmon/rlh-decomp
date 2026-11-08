/* screen00_draw 0x172698: draws the gameplay HUD for the player: the lock-on
 * reticle's projection, then the scope, the missile view or the panels
 * (verified from the disassembly; roles inferred from the port's notes). */
#include "hud.h"
#include "actor.h"
#include "gameplay.h"
#include "weapon.h"
#include "player.h"

void screen00_draw(void)
{
    if (!controlled_actor)
        return;
    if (controlled_actor->kind != 5)
        return;
    if (update_counter - hud_reticle_frame < 2)
        hud_reticle_project();
    if (scope_view_active) {
        ui_camera_begin(0, 0, 0, 0, 0);
        gs_reg_set(1, 0);
        if (player_scope_view_flag)
            hud_scope_alt_draw();
        else
            hud_scope_draw();
    } else if (player_scope_pending_end) {
        ui_camera_begin(0, 0, 0, 0, 0);
        gs_reg_set(1, 0);
        hud_missile_draw();
    } else {
        ui_camera_begin(0, 0, 0, 1, 1);
        gs_reg_set(1, 0);
        hud_reticle_draw();
        hud_panel_draw(0);
    }
    gs_reg_set(1, 1);
    hud_end();
    /* The original calls hud_end and returns (no tail call); hud_end reads stack the calls before it left,
     * so the frame must be the original's 16 bytes at that call (verified: swap check). */
    __asm__ __volatile__("");
}
