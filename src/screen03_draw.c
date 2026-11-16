/* screen03_draw 0x16c6b0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The brightness screen (screen 3): the panel models (412, 413), the slider's frame marker (333, drawn
 * twice: at -0.136 and at 0) and the cursor marker (332, at 0.068), the title and the two labels in the ammo text's colour, then the
 * slider (video_slider_draw) (verified from the words; the models' roles inferred). */
#include "ui_draw.h"
#include "hud.h"
#include "screen.h"

typedef struct { unsigned char c[4]; } Rgba;   /* a 4-byte copy of the colour (the game copies it with lwl/lwr) */

void screen03_draw(void)
{
    RwMatrix place;
    Rgba colour = *(Rgba *)hud_ammo_colour;

    ui_camera_begin(0, 0, 0, 1, 1);
    matrix_identity(&place);
    place.pos.z = -0.44f;
    ui_model_render(&place, MODEL_CLUMP(412), 1);
    ui_model_render(&place, MODEL_CLUMP(413), 1);
    place.pos.y = -0.136f;
    ui_model_render(&place, MODEL_CLUMP(333), 1);
    place.pos.y = 0.0f;
    ui_model_render(&place, MODEL_CLUMP(333), 1);
    place.pos.y = 0.068f;
    ui_model_render(&place, MODEL_CLUMP(332), 1);
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    text_set_colour(colour.c);
    text_from_fb_x(246, 130);
    text_layout(strings_res + 0x6948, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(200, 318);
    text_layout(strings_res + 0x79f9, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(200, 181);
    text_layout(strings_res + 0x69e1, 0, 0, 1, 0, 1.0f);
    hud_end();
    video_slider_draw();
}
