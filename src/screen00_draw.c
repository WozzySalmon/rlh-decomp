/* screen00_draw 0x172698: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since hud_reticle_frame
 * is the file's OWN data and each arm ends with its own gs_reg_set(1,1)/hud_end, gs_reg_set called through an int
 * cast).
 * Draws the gameplay HUD for the player: the lock-on
 * reticle's projection, then the scope, the missile view or the panels
 * (verified from the disassembly; roles inferred from the port's notes). */
#include "hud.h"
#include "actor_kind.h"
#include "actor.h"
#include "gameplay.h"
#include "weapon.h"
#include "player.h"

OWN(0x40fe78, unsigned int hud_reticle_frame);

/* The original calls gs_reg_set as a function returning a value (verified: its own code sets v0 before jr ra, and
 * the load after the first call here goes to v1, which GCC only does for a callee with a result; the header has it
 * returning void). Its result is not used here. */
#define gs_write ((int (*)(int, int))gs_reg_set)

/* The original has the gs_reg_set(1, 1)/hud_end pair twice in its code: once shared by the scope and missile arms
 * and once in the panel arm, which is why each arm here ends with its own pair (verified: the disassembly). */
void screen00_draw(void)
{
    if (!controlled_actor)
        return;
    if (controlled_actor->kind != KIND_PLAYER)
        return;
    if (update_counter - hud_reticle_frame < 2)
        hud_reticle_project();
    if (scope_view_active) {
        ui_camera_begin(0, 0, 0, 0, 0);
        gs_write(1, 0);
        if (player_scope_view_flag)
            hud_scope_alt_draw();
        else
            hud_scope_draw();
        gs_write(1, 1);
        hud_end();
    } else if (player_scope_pending_end) {
        ui_camera_begin(0, 0, 0, 0, 0);
        gs_write(1, 0);
        hud_missile_draw();
        gs_write(1, 1);
        hud_end();
    } else {
        ui_camera_begin(0, 0, 0, 1, 1);
        gs_write(1, 0);
        hud_reticle_draw();
        hud_panel_draw(0);
        gs_write(1, 1);
        hud_end();
    }
}
