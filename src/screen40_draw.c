/* screen40_draw 0x174a20: byte for byte the original's (match_check.py: MATCH, 2026-11-09). Draws the save list
 * (screen 40) (inferred): the same layout as screen39_draw but with four rows always shown, other title strings and
 * the second title at x 274 (verified from the disassembly). Two source forms are the match's (verified by
 * match_check): the row's 0.068 is held in a local set before the loop (the original loads it into $f21 before the
 * 0.034 into $f20), and text_layout takes its scale last (text.h; the original sets t0 before the jal). */
#include "ui_draw.h"
#include "hud.h"
#include "card_menu.h"

/* text_layout takes its scale last (text.h: the original sets f12 after t0). */
#define layout(t, a1, m, a3, r, s) text_layout(t, a1, m, a3, r, s)

void screen40_draw(void)
{
    RwMatrix matrix;
    struct { unsigned char c[4]; } colour;
    int i;
    float top;

    ui_camera_begin(0, 0, 0, 1, 1);
    matrix_identity(&matrix);
    matrix.pos.z = -0.44f;
    ui_model_render(&matrix, model_records[412].clump, 1);
    ui_model_render(&matrix, model_records[413].clump, 1);
    top = 0.068f;
    for (i = 0; i < 5; i++) {
        matrix.pos.y = -((float)i * 0.034f);
        ui_model_render(&matrix, model_records[333].clump, 1);
        matrix.pos.y = top - (float)menu_block.card_list.row * 0.034f;
        ui_model_render(&matrix, model_records[332].clump, 1);
    }
    font_current = 0;
    colour = *(typeof(colour) *)hud_ammo_colour;
    text_set_clip(10, 10, 438, 785);
    colour.c[3] = 255;
    text_set_colour(colour.c);
    text_from_fb_x(230, 130);
    layout(strings_res + 26990, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(274, 318);
    layout(strings_res + 27055, 0, 0, 1, 0, 1.0f);
    for (i = menu_block.card_list.top; i < menu_block.card_list.top + 4; i++) {
        text_from_fb_x(220, (short)((i - menu_block.card_list.top) * 35 + 181));
        layout((char *)card_list_text + i * 39, 0, 0, 1, 0, 1.0f);
    }
    hud_end();
}
