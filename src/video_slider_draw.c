/* video_slider_draw 0x16c468: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The brightness slider (screen 3): ten ticks 0.008 apart from x 0.1 (model 365 for the ticks below
 * the level, 366 for the rest), then the slider's end caps on a rotated matrix: model 403 (x 0.045) while the level is below 10 and
 * 404 (x 0.16) once it is above 0 (verified from the words; the models' roles inferred). */
#include "ui_draw.h"
#include "hud.h"
#include "screen.h"

typedef struct { unsigned char c[4]; } Rgba;   /* a 4-byte copy of the colour (the game copies it with lwl/lwr) */

void video_slider_draw(void)
{
    RwMatrix place;
    Rgba colour;
    RwV3d right_axis;
    RwV3d up_axis;
    RwV3d *axis;
    int i;
    int level;

    ui_camera_begin(0, 0, 0, 1, 1);
    matrix_identity(&place);
    colour = *(Rgba *)slider_tick_colour;
    place.pos.x = 0.1f;
    place.pos.y = 0.032f;
    place.pos.z = -0.44f;
    hud_lerp_colour(-1.0f, colour.c, colour.c, 365, 0, 1, 0);
    level = menu_block.brightness.level;
    for (i = 0; i < 10; i++) {
        if (i >= level)
            ui_model_render(&place, MODEL_CLUMP(366), 1);
        else
            ui_model_render(&place, MODEL_CLUMP(365), 1);
        place.pos.x += 0.008f;
    }
    matrix_identity(&place);
    axis = &right_axis;
    right_axis.x = 0.0f;           /* y through a pointer, x and z by name: the game's code addresses y off a saved register */
    axis->y = -1.0f;
    right_axis.z = 0.0f;
    up_axis.x = 1.0f;
    up_axis.y = 0.0f;
    up_axis.z = 0.0f;
    place.right.x = right_axis.x;
    place.right.y = right_axis.y;
    place.right.z = right_axis.z;
    place.up.x = up_axis.x;
    place.up.y = up_axis.y;
    place.up.z = up_axis.z;
    place.pos.y = -0.144f;
    place.pos.z = -0.44f;
    if (menu_block.brightness.level < 10) {
        place.pos.x = 0.045f;
        ui_model_render(&place, MODEL_CLUMP(403), 1);
    }
    if (menu_block.brightness.level > 0) {
        place.pos.x = 0.16f;
        ui_model_render(&place, MODEL_CLUMP(404), 1);
    }
    hud_end();
}
