/* screen04_draw 0x16cde8: byte for byte the original's (match_check.py: MATCH, 2026-11-08). The sound options screen (screen 4): the panel models (412, 413), the row markers (333, at -0.136
 * and twice more at -i * 0.034), the cursor marker (332, at 0.068 - row * 0.034), the title, the footer, the three output-mode labels
 * (x 230, 370, 480 on the first row: the chosen mode in full alpha minus 100 per cursor row, the others at 64) and the volume label (alpha 255
 * on its row, else 64), all in the ammo text's colour, then the slider (audio_sliders_draw) (verified from the words; the models' roles
 * inferred). */
#include "ui_draw.h"
#include "hud.h"
#include "screen.h"

typedef struct { unsigned char c[4]; } Rgba;   /* a 4-byte copy of the colour (the game copies it with lwl/lwr) */
/* text_layout with its float (the scale) as the LAST parameter: the original sets f12 after t0 (verified: the match needs this order;
 * text.h declares the float before the raster, which schedules the other way round; the ABI passes both alike). */
typedef char *(*TextLayoutFn)(char *text, int a1, int mode, int a3, void *raster, float scale);
#define layout(t, a1, m, a3, r, s) ((TextLayoutFn)text_layout)(t, a1, m, a3, r, s)

void screen04_draw(void)
{
    RwMatrix place;
    Rgba colour = *(Rgba *)hud_ammo_colour;
    signed char *mode;
    int i;
    int lit = 255;      /* kept in registers across the calls, as in the original */
    int dim = 64;

    ui_camera_begin(0, 0, 0, 1, 1);
    if (menu_block.sound.row == 0)
        mode = &menu_block.sound.level;
    else
        mode = &menu_block.sound.other;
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
    place.pos.y = 0.068f - (float)menu_block.sound.row * 0.034f;
    ui_model_render(&place, MODEL_CLUMP(332), 1);
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    text_set_colour(colour.c);
    text_from_fb_x(250, 130);
    layout(strings_res + 0x6942, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(200, 318);
    layout(strings_res + 0x79f9, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(230, 181);
    colour.c[3] = (*mode == 0) ? lit - menu_block.sound.row * 100 : dim;
    text_set_colour(colour.c);
    layout(strings_res + 0x6baa, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(370, 181);
    colour.c[3] = (*mode == 1) ? lit - menu_block.sound.row * 100 : dim;
    text_set_colour(colour.c);
    layout(strings_res + 0x6b9e, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(480, 181);
    colour.c[3] = (*mode == 2) ? lit - menu_block.sound.row * 100 : dim;
    text_set_colour(colour.c);
    layout(strings_res + 0x6ba5, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(200, 216);
    colour.c[3] = (menu_block.sound.row == 1) ? lit : dim;
    text_set_colour(colour.c);
    layout(strings_res + 0x6bb3, 0, 0, 1, 0, 1.0f);
    hud_end();
    audio_sliders_draw();
}
