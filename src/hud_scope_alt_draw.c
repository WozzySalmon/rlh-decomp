/* hud_scope_alt_draw 0x171538: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * draws the alternate scope HUD. The first time it files the model's shaft atomic (hud_scope_alt_models_draw)
 * and starts its sway (sway_add_scope on model 375); then it draws the scope model (375) on the reticle matrix moved to z -0.14 with the
 * sway applied, the range ("%5.1fm", "999.9m" from 1000 up) at 10, 10, the held weapon's rounds (message 19) at 10, 408, the zoom
 * ("%5.1fx") at 492, 10, the two angle readouts at 492, 25 and 492, 40, and the name of the target in the sights (string_lookup in
 * item_names) at 10, 25, in red for target kind 6 (verified from the words; roles inferred). */
#include "hud.h"
#include "actor_kind.h"
#include "ui_draw.h"
#include "screen.h"
#include "text.h"
#include "strings.h"
#include "system.h"
#include "container.h"
#include "gameplay.h"
#include "player.h"

OWN(0x40fdc0, int scope_alt_ready);
OWN(0x40fe20, void *scope_alt_shaft);

void hud_scope_alt_draw(void)
{
    RwMatrix place;
    unsigned char colour[4];
    unsigned char red[4];
    char line[80];
    int rounds;
    struct Actor *target;

    if (scope_alt_ready == 0) {
        hud_scope_alt_models_draw();
        sway_add_scope(MODEL_CLUMP(375), scope_alt_shaft, 0.05f, 19.0f, 3.79f);
        scope_alt_ready = 1;
    }
    matrix_copy(&place, &hud_reticle_matrix);
    place.pos.z = -0.145f;
    place.pos.x = 0.0f;
    place.pos.y = 0.0f;
    sway_apply_scope(MODEL_CLUMP(375));
    ui_model_render(&place, MODEL_CLUMP(375), 1);
    text_colour(colour, 1);
    red[0] = 240;
    red[2] = red[1] = 76;
    red[3] = colour[3];
    if (scope_view.range < 1000.0f)
        sprintf(line, "%5.1fm", scope_view.range);
    else
        sprintf(line, "999.9m");
    text_draw_hud_string(line, 10, 10, colour, 0);
    if (((Player *)controlled_actor)->weapon != 0)
        actor_send_message((Actor *)((Player *)controlled_actor)->weapon, 0, MSG_AMMO, (int)&rounds, 0);
    sprintf(line, "%5d", rounds);
    text_draw_hud_string(line, 10, 408, colour, 0);
    sprintf(line, "%5.1fx", scope_view.zoom);
    text_draw_hud_string(line, 492, 10, colour, 1);
    sprintf(line, "%5.1f", -scope_view.angle_a);
    text_draw_hud_string(line, 492, 25, colour, 1);
    sprintf(line, "%5.1f", scope_view.angle_b);
    text_draw_hud_string(line, 492, 40, colour, 1);
    target = scope_view.target;
    if (target != 0 && (target->flags2 & 0x40)) {
        if (target->kind == KIND_NPC)
            text_draw_hud_string(string_lookup(item_names, target->type), 10, 25, red, 0);
        else
            text_draw_hud_string(string_lookup(item_names, target->type), 10, 25, colour, 0);
    }
}
