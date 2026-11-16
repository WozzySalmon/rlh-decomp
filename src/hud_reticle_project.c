/* hud_reticle_project 0x172500: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Projects the stored lock-on position (hud_reticle_position) through the game camera's
 * matrix (game_view + 32) and keeps the perspective-divided x and y (hud_reticle_x, hud_reticle_y, read by hud_reticle_draw) and the
 * depth (hud_reticle_z). Verified from the words; roles inferred. */
#include "hud.h"
#include "ui_draw.h"
#include "weapon.h"
#include "camera.h"
#include "renderware.h"

/* x, y, z are one record at 0x41dfc0 (verified: one lui base) */
#define RETICLE (*(RwV3d *)&hud_reticle_x)

void hud_reticle_project(void)
{
    RwV3d out;
    RwV3d in;
    RwV3d screen;

    in = hud_reticle_position;
    RwV3dTransformPoints(&out, &in, 1, (char *)game_view + 32);
    screen.z = RETICLE.z = out.z;
    RETICLE.x = out.x / out.z;
    RETICLE.y = out.y / out.z;
    screen.x = RETICLE.x;
    screen.y = RETICLE.y;
    out.x = RETICLE.x;
    out.y = RETICLE.y;
}
