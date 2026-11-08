/* screen65_draw 0x16d7d0: the New Game choice (screen 65): the panel models, a row marker per choice, the cursor marker at the
 * chosen row, the title and the two choices' labels, the chosen one in full alpha and the other at 64 (verified from the
 * disassembly; the models' roles inferred). */
#include "ui_draw.h"
#include "save_list.h"

void screen65_draw(void)
{
    RwMatrix place;
    unsigned char colour[4];
    int i;

    colour[0] = hud_ammo_colour[0];
    colour[1] = hud_ammo_colour[1];
    colour[2] = hud_ammo_colour[2];
    colour[3] = hud_ammo_colour[3];
    ui_camera_begin(0, 0, 0, 1, 1);
    matrix_identity(&place);
    place.pos.z = -0.44f;
    ui_model_render(&place, MODEL_CLUMP(412), 1);
    ui_model_render(&place, MODEL_CLUMP(413), 1);
    place.pos.y = -0.136f;
    ui_model_render(&place, MODEL_CLUMP(333), 1);
    for (i = 0; i < 2; i++) {
        place.pos.y = -((float)i * 0.034f);
        ui_model_render(&place, MODEL_CLUMP(333), 1);
    }
    place.pos.y = 0.068f - (float)SAVE_LIST_ROW * 0.034f;
    ui_model_render(&place, MODEL_CLUMP(332), 1);
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    text_set_colour(colour);
    text_from_fb_x(228, 130);
    text_layout(strings_res + 0x79a8, 0, 0, 1, 1.0f, 0);
    text_from_fb_x(250, 318);
    text_layout(strings_res + 0x79c3, 0, 0, 1, 1.0f, 0);
    text_from_fb_x(200, 181);
    colour[3] = (SAVE_LIST_ROW == 0) ? 255 : 64;
    text_set_colour(colour);
    text_layout(strings_res + 0x6a3a, 0, 0, 1, 1.0f, 0);
    text_from_fb_x(200, 216);
    colour[3] = (SAVE_LIST_ROW == 1) ? 255 : 64;
    text_set_colour(colour);
    text_layout(strings_res + 0x6a43, 0, 0, 1, 1.0f, 0);
    hud_end();
}
