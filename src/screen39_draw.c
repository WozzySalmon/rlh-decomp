/* screen39_draw 0x174558: UNCHECKED (match_check.py: NO MATCH, 50 words differ, ours 165 words, original 165; the
 * original clamps the shown-row count to 4 with a branch (bne over one addiu) where GCC always emits movz, which shifts
 * the prologue, and its first text_layout call is scheduled with t0 set before the jal). Draws the load list (screen 39)
 * (inferred): the panel models (records 412, 413), five row-bar models stepped down 0.034 each with the cursor bar
 * (record 332) at the cursor row, the two title texts, and the shown rows (up to 4 from the top entry, 35 pixels apart)
 * of the save slot table at 0x41e0a8 (verified from the disassembly; the screen's role is inferred). */
#include "ui_draw.h"
#include "hud.h"
#include "card_menu.h"

OWN(0x40fed0, int card_list_count);   /* how many entries the list holds (verified use; the writer is card_build_save_slot_list) */

void screen39_draw(void)
{
    RwMatrix matrix;
    struct { unsigned char c[4]; } colour;
    int rows = card_list_count;
    int i;

    if (rows > 4)
        rows = 4;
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
    text_layout(strings_res + 27045, 0, 0, 1, 1.0f, 0);
    text_from_fb_x(250, 318);
    text_layout(strings_res + 31171, 0, 0, 1, 1.0f, 0);
    for (i = menu_block.card_list.top; i < menu_block.card_list.top + rows; i++) {
        text_from_fb_x(220, (short)((i - menu_block.card_list.top) * 35 + 181));
        text_layout(card_list_text[i], 0, 0, 1, 1.0f, 0);
    }
    hud_end();
}
