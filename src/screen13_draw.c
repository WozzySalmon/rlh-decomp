/* screen13_draw 0x168ba0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own gp-relative
 * globals declared OWN (own_fix.py)).
 * The CCT menu: the frame model (415) and four models (357 to 360) a little lower, the four rows' texts
 * (Ventilation, Robot, Security Field in the valid or the invalid colour, Exit always valid), the cursor model
 * (355) at the picked row's height, then the overlay pass ends. */
#include "cct.h"
#include "ui_draw.h"
OWN(0x40fbe8, unsigned char cct_colour_row[4]);   /* reached gp-relative in the original (own_fix.py) */
OWN(0x40fbf0, unsigned char cct_colour_invalid[4]);   /* reached gp-relative in the original (own_fix.py) */

void screen13_draw(void)
{
    ui_camera_begin(0, 0, 0, 1, 1);
    gs_reg_set(1, 0);
    ui_model_render(&cct_menu_matrix, MODEL_CLUMP(415), 1);
    cct_menu_matrix.pos.y = 0.025f;
    ui_model_render(&cct_menu_matrix, MODEL_CLUMP(357), 1);
    ui_model_render(&cct_menu_matrix, MODEL_CLUMP(358), 1);
    ui_model_render(&cct_menu_matrix, MODEL_CLUMP(359), 1);
    ui_model_render(&cct_menu_matrix, MODEL_CLUMP(360), 1);
    cct_menu_matrix.pos.y = 0.0f;
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    text_set_colour(cct_row_valid[0] ? cct_colour_row : cct_colour_invalid);
    text_from_fb_x(260, 147);
    text_layout(strings_res + 27935, 0, 0, 1, 0, 1.0f);
    text_set_colour(cct_row_valid[1] ? cct_colour_row : cct_colour_invalid);
    text_from_fb_x(285, 192);
    text_layout(strings_res + 27956, 0, 0, 1, 0, 1.0f);
    text_set_colour(cct_row_valid[2] ? cct_colour_row : cct_colour_invalid);
    text_from_fb_x(244, 238);
    text_layout(strings_res + 27962, 0, 0, 1, 0, 1.0f);
    text_set_colour(cct_colour_row);
    text_from_fb_x(300, 283);
    text_layout(strings_res + 27977, 0, 0, 1, 0, 1.0f);
    cct_cursor_matrix.pos.y = cct_row_y[cct_screen.slot];
    ui_model_render(&cct_cursor_matrix, MODEL_CLUMP(355), 1);
    gs_reg_set(1, 1);
    hud_end();
}
