/* screen05_draw 0x16d458: byte for byte the original's (match_check.py: MATCH, 2026-11-08). The toggle options screen (screen 5): the panel models (412, 413), the row markers (333 at -0.136 and at 0)
 * and the cursor marker (332 at 0.068), the title and footer, then two choices ("/" between them) in the ammo text's colour: the first in
 * full alpha while the shared block's byte 5 is 0 and the second while it is 1, the other at 64 (verified from the words; the models'
 * and texts' roles inferred). */
#include "ui_draw.h"
#include "hud.h"
#include "screen.h"

typedef struct { char c[4]; } Rgba;   /* a 4-byte copy of the colour (the game copies it with lwl/lwr; char: the alpha ternary gives -1 for 255) */
/* text_layout with its float (the scale) as the LAST parameter: the original's call sets f12 after t0 (verified: the match needs this order;
 * text.h declares the float before the raster, which schedules the other way round; the same function, the ABI passes both alike). */
typedef char *(*TextLayoutFn)(char *text, int a1, int mode, int a3, void *raster, float scale);
#define layout(t, a1, m, a3, r, s) ((TextLayoutFn)text_layout)(t, a1, m, a3, r, s)

void screen05_draw(void)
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
    text_set_colour((unsigned char *)colour.c);
    text_from_fb_x(246, 130);
    layout(strings_res + 0x694e, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(200, 318);
    layout(strings_res + 0x79f9, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(200, 181);
    layout(strings_res + 0x694e, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(460, 181);
    colour.c[3] = (menu_block.sound.level == 0) ? 255 : 64;
    text_set_colour((unsigned char *)colour.c);
    layout(strings_res + 0x6a07, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(498, 181);
    *(unsigned char *)&colour.c[3] = 255;
    text_set_colour((unsigned char *)colour.c);
    layout(toggle_separator_text, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(510, 181);
    colour.c[3] = (menu_block.sound.level == 1) ? 255 : 64;
    text_set_colour((unsigned char *)colour.c);
    layout(strings_res + 0x6a0a, 0, 0, 1, 0, 1.0f);
    hud_end();
}
