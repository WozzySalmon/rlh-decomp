/* screen41_draw 0x174f18: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * Draws the Yes / No confirm
 * prompt (screen 41) (inferred): panel models 412, 413, 333 (twice, the second 0.136 down), 332, the two choice models
 * (361, 362) faded by the choice with menu_model_alpha_fade, the prompt text and the two choice labels, the chosen one
 * drawn at alpha -1 (the full byte, 0xff) and the other at 64 (verified from the disassembly).
 * The forms the words need (all inferred from them): the colour's bytes are `signed char`, so a `-1` stored into one is
 * the sign-extended constant the original's `addiu v1,zero,-1` materialises (an `unsigned char` member gives `255`);
 * the prompt's alpha is a named `int lit = 255`, which keeps 255 in a saved register from the prologue and stores it
 * with `sb`, as the original does. */
#include "ui_draw.h"
#include "hud.h"
#include "card_menu.h"

void screen41_draw(void)
{
    RwMatrix matrix;
    struct { signed char c[4]; } colour;
    int lit = 255;

    ui_camera_begin(0, 0, 0, 1, 1);
    matrix_identity(&matrix);
    matrix.pos.z = -0.44f;
    ui_model_render(&matrix, model_records[412].clump, 1);
    ui_model_render(&matrix, model_records[413].clump, 1);
    ui_model_render(&matrix, model_records[333].clump, 1);
    matrix.pos.y = -0.136f;
    ui_model_render(&matrix, model_records[333].clump, 1);
    matrix.pos.y = 0.068f;
    ui_model_render(&matrix, model_records[332].clump, 1);
    matrix.pos.x = -0.15f;
    matrix.pos.y = 0.05f;
    menu_model_alpha_fade(362, menu_block.card_list.choice ? 64 : -1, 25);
    ui_model_render(&matrix, model_records[362].clump, 1);
    matrix.pos.x = -0.09f;
    menu_model_alpha_fade(361, menu_block.card_list.choice == 1 ? -1 : 64, 25);
    ui_model_render(&matrix, model_records[361].clump, 1);
    font_current = 0;
    colour = *(typeof(colour) *)hud_ammo_colour;
    text_set_clip(10, 10, 438, 630);
    colour.c[3] = lit;
    text_set_colour((const unsigned char *)colour.c);
    text_from_fb_x(230, 130);
    text_layout(strings_res + 26990, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(250, 318);
    text_layout(strings_res + 31171, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(209, 181);
    text_layout(strings_res + 27015, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(287, 250);
    colour.c[3] = menu_block.card_list.choice == 0 ? -1 : 64;
    text_layout(strings_res + 28115, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(440, 250);
    colour.c[3] = menu_block.card_list.choice == 1 ? -1 : 64;
    text_layout(strings_res + 28111, 0, 0, 1, 0, 1.0f);
    hud_end();
}
