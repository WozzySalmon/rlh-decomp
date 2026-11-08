/* menu_draw 0x16c0e8: the save / load list screen: the panel models, the title (by the game state) and the footer text, then the
 * six rows (two columns of three): a row marker, the cursor marker on the chosen row, and each row's name, the chosen one in full
 * alpha and the rest at 64; in game state 0 the first and third rows are red (verified from the disassembly; roles inferred). */
#include "ui_draw.h"
#include "save_list.h"
#include "strings.h"

void menu_draw(void)
{
    RwMatrix place;
    unsigned char colour[4];
    int i;

    ui_camera_begin(0, 0, 0, 1, 1);
    matrix_identity(&place);
    place.pos.z = -0.44f;
    ui_model_render(&place, MODEL_CLUMP(412), 1);
    ui_model_render(&place, MODEL_CLUMP(413), 1);
    place.pos.y = -0.136f;
    ui_model_render(&place, MODEL_CLUMP(333), 1);
    font_current = 0;
    colour[0] = hud_ammo_colour[0];
    colour[1] = hud_ammo_colour[1];
    colour[2] = hud_ammo_colour[2];
    colour[3] = hud_ammo_colour[3];
    text_set_clip(10, 10, 438, 630);
    colour[3] = 255;
    text_set_colour(colour);
    text_from_fb_x(246, 130);
    if (game_state == 0)
        text_layout(strings_res + 0x6958, 0, 0, 1, 1.0f, 0);
    else
        text_layout(strings_res + 0x6a33, 0, 0, 1, 1.0f, 0);
    text_from_fb_x(250, 318);
    text_layout(strings_res + 0x79c3, 0, 0, 1, 1.0f, 0);
    i = 0;
    do {
        place.pos.x = -0.04f;
        if (i >= 3)
            place.pos.x = 0.110000007f;
        if (game_state == 0 && (i == 0 || i == 2)) {
            colour[1] = 35;
            colour[0] = 255;
            colour[2] = 35;
        }
        place.pos.y = (float)(i % 3) * 0.032f;
        ui_model_render(&place, MODEL_CLUMP(335), 1);
        if (SAVE_LIST_ROW == i)
            ui_model_render(&place, MODEL_CLUMP(334), 1);
        colour[3] = (SAVE_LIST_ROW == i) ? 255 : 64;
        text_set_colour(colour);
        text_from_fb_x(i > 2 ? 498 : 295, 249 - (i % 3) * 32);
        text_layout(string_lookup(menu_row_names, i), 0, 2, 1, 1.0f, 0);
        i++;
        colour[0] = 191;
        colour[1] = 152;
        colour[2] = 67;
    } while (i < 6);
    hud_end();
}
