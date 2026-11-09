/* screen39_draw 0x174558: byte for byte the original's (match_check.py: MATCH, 2026-11-09). Draws the load list
 * (screen 39) (inferred): the panel models (records 412, 413), five row-bar models stepped down 0.034 each with the
 * cursor bar (record 332) at the cursor row, the two title texts, and the shown rows (up to 4 from the top entry,
 * 35 pixels apart) of the save slot table at 0x41e0a8 (verified from the disassembly; the screen's role is inferred).
 * The clamp's arm also resets the loop counter: that store is dead (the for loop sets it) and is there to keep GCC's
 * jump pass from turning the clamp into a conditional move, which the original's branch shows it did not (inferred:
 * the source form; verified: the branch). Pinning the three locals is a matching aid that writes no instruction of its
 * own: the original keeps the 0.068 and 0.034 steps in $f21 and $f20 and the cursor row's y in $f0, and no unpinned
 * source shape gave those registers or the constants' load order. */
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
    register float top asm("$f21");
    register float step asm("$f20");
    register float y asm("$f0");

    if (rows > 4) {
        rows = 4;
        i = 0;
    }
    ui_camera_begin(0, 0, 0, 1, 1);
    top = 0.068f;
    step = 0.034f;
    matrix_identity(&matrix);
    matrix.pos.z = -0.44f;
    ui_model_render(&matrix, model_records[412].clump, 1);
    ui_model_render(&matrix, model_records[413].clump, 1);
    for (i = 0; i < 5; i++) {
        matrix.pos.y = -((float)i * step);
        ui_model_render(&matrix, model_records[333].clump, 1);
        y = top - (float)menu_block.card_list.row * step;
        matrix.pos.y = y;
        ui_model_render(&matrix, model_records[332].clump, 1);
    }
    font_current = 0;
    colour = *(typeof(colour) *)hud_ammo_colour;
    text_set_clip(10, 10, 438, 785);
    colour.c[3] = 255;
    text_set_colour(colour.c);
    text_from_fb_x(230, 130);
    text_layout(strings_res + 27045, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(250, 318);
    text_layout(strings_res + 31171, 0, 0, 1, 0, 1.0f);
    for (i = menu_block.card_list.top; i < menu_block.card_list.top + rows; i++) {
        text_from_fb_x(220, (short)((i - menu_block.card_list.top) * 35 + 181));
        text_layout(card_list_text[i], 0, 0, 1, 0, 1.0f);
    }
    hud_end();
}
