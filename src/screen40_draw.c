/* screen40_draw 0x174a20: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 158 words, original 158; the
 * original loads the 0.068 constant into $f21 before the 0.034 one ($f20), and schedules the first text_layout's t0
 * setup before the jal). Draws the save list (screen 40) (inferred): the same layout as screen39_draw but with four rows
 * always shown, other title strings and the second title at x 274 (verified from the disassembly). */
#include "ui_draw.h"
#include "hud.h"
#include "card_menu.h"

void screen40_draw(void)
{
    RwMatrix matrix;
    struct { unsigned char c[4]; } colour;
    int i;

    ui_camera_begin(0, 0, 0, 1, 1);
    matrix_identity(&matrix);
    matrix.pos.z = -0.44f;
    ui_model_render(&matrix, model_records[412].clump, 1);
    ui_model_render(&matrix, model_records[413].clump, 1);
    for (i = 0; i < 5; i++) {
        matrix.pos.y = -((float)i * 0.034f);
        ui_model_render(&matrix, model_records[333].clump, 1);
        matrix.pos.y = 0.068f - (float)menu_block.card_list.row * 0.034f;
        ui_model_render(&matrix, model_records[332].clump, 1);
    }
    font_current = 0;
    colour = *(typeof(colour) *)hud_ammo_colour;
    text_set_clip(10, 10, 438, 785);
    colour.c[3] = 255;
    text_set_colour(colour.c);
    text_from_fb_x(230, 130);
    text_layout(strings_res + 26990, 0, 0, 1, 1.0f, 0);
    text_from_fb_x(274, 318);
    text_layout(strings_res + 27055, 0, 0, 1, 1.0f, 0);
    for (i = menu_block.card_list.top; i < menu_block.card_list.top + 4; i++) {
        text_from_fb_x(220, (short)((i - menu_block.card_list.top) * 35 + 181));
        text_layout((char *)card_list_text + i * 39, 0, 0, 1, 1.0f, 0);
    }
    hud_end();
}
