/* menu_draw 0x16c0e8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the colour record's alpha
 * is a signed byte (its 255 is the original's -1), the original tests the loop's own condition again at the top
 * with its value in a saved register (the two dead else arms), and the text row's x is chosen as i < 3 rather than
 * i > 2, which changes which comparison the x test reuses).
 * The save / load list screen: the panel models, the title (by the game state) and the footer text, then the
 * six rows (two columns of three): a row marker, the cursor marker on the chosen row, and each row's name, the chosen one in full
 * alpha and the rest at 64; in game state 0 the first and third rows are red (verified from the disassembly; roles inferred).
 * The colour record's alpha is a signed byte: the original stores -1 there (verified: addiu v0,zero,-1 then sb), the three
 * colour bytes unsigned. The two `if (i < 6)` arms in the loop are the original's: it keeps the loop's own condition in a saved
 * register and tests it again at the top (verified from the words); inside the body i is always below 6, so their else arms are
 * never taken. */
#include "ui_draw.h"
#include "save_list.h"
#include "strings.h"

void menu_draw(void)
{
    RwMatrix place;
    struct { unsigned char c[3]; signed char a; } colour;   /* the alpha is signed (the original's -1 store) */
    int i;
    int x;
    int y;

    ui_camera_begin(0, 0, 0, 1, 1);
    matrix_identity(&place);
    place.pos.z = -0.44f;
    ui_model_render(&place, model_records[412].clump, 1);
    ui_model_render(&place, model_records[413].clump, 1);
    place.pos.y = -0.136f;
    ui_model_render(&place, model_records[333].clump, 1);
    font_current = 0;
    colour = *(typeof(colour) *)hud_ammo_colour;
    text_set_clip(10, 10, 438, 630);
    colour.a = 255;
    text_set_colour(colour.c);
    text_from_fb_x(246, 130);
    if (game_state == 0)
        text_layout(strings_res + 0x6958, 0, 0, 1, 0, 1.0f);
    else
        text_layout(strings_res + 0x6a33, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(250, 318);
    text_layout(strings_res + 0x79c3, 0, 0, 1, 0, 1.0f);
    i = 0;
    do {
        place.pos.x = -0.04f;
        if (i >= 3)
            place.pos.x = 0.110000007f;
        if (game_state == 0 && (i == 0 || i == 2)) {
            colour.c[1] = 35;
            colour.c[0] = 255;
            colour.c[2] = 35;
        }
        if (i < 6)   /* the original's second test of the loop condition; dead inside the body */
            place.pos.y = (float)(i % 3) * 0.032f;
        else
            place.pos.y = -0.032f;
        ui_model_render(&place, model_records[335].clump, 1);
        if (menu_block.card_list.row == i)
            ui_model_render(&place, model_records[334].clump, 1);
        x = i < 3 ? 295 : 498;
        if (i < 6)
            y = 249 - (i % 3) * 32;
        else
            y = 281;
        colour.a = (menu_block.card_list.row == i) ? 255 : 64;
        text_set_colour(colour.c);
        text_from_fb_x(x, y);
        text_layout(string_lookup(menu_row_names, i), 0, 2, 1, 0, 1.0f);
        i++;
        colour.c[0] = 191;
        colour.c[1] = 152;
        colour.c[2] = 67;
    } while (i < 6);
    hud_end();
}
