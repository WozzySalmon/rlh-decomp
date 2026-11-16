/* screen65_draw 0x16d7d0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the colour is
 * copied as a 4-byte struct, the 255 and 64 are named locals kept in registers, and the row byte is read off a
 * signed char pointer to menu_block set after the models).
 * The New Game choice (screen 65): the panel models, a row marker per choice, the cursor marker at the
 * chosen row, the title and the two choices' labels, the chosen one in full alpha and the other at 64 (verified from the
 * disassembly; the models' roles inferred). */
#include "ui_draw.h"
#include "save_list.h"
#include "hud.h"

typedef struct { unsigned char c[4]; } Rgba;   /* a 4-byte copy of the colour (the game copies it with lwl/lwr) */

void screen65_draw(void)
{
    RwMatrix place;
    Rgba colour = *(Rgba *)hud_ammo_colour;
    int i;
    signed char *mb;
    int lit = 255;      /* kept in registers across the calls, as in the original */
    int dim = 64;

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
    mb = (signed char *)&menu_block;
    place.pos.y = 0.068f - (float)mb[4] * 0.034f;
    ui_model_render(&place, MODEL_CLUMP(332), 1);
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    text_set_colour(colour.c);
    text_from_fb_x(228, 130);
    text_layout(strings_res + 0x79a8, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(250, 318);
    text_layout(strings_res + 0x79c3, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(200, 181);
    colour.c[3] = (mb[4] == 0) ? lit : dim;
    text_set_colour(colour.c);
    text_layout(strings_res + 0x6a3a, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(200, 216);
    colour.c[3] = (mb[4] == 1) ? lit : dim;
    text_set_colour(colour.c);
    text_layout(strings_res + 0x6a43, 0, 0, 1, 0, 1.0f);
    hud_end();
}
