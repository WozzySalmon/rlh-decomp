/* audio_sliders_draw 0x16caa8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The sound options screen's slider (called by screen04_draw): ten ticks 0.008 apart from x 0.1 at y -0.002 (model
 * 365
 * for the ticks below the volume, 366 for the rest; the tick colour is eased with hud_lerp_colour, the bright one only when the volume row is the
 * cursor row), then the end caps on a rotated matrix: with the cursor on the output-mode row (row 0) at y -0.144, model 403 (x 0.045) while
 * the mode is below 2 and model 404 (x -0.009) once it is above 0; on the volume row at y -0.178, model 403 (x 0.045) while the volume is
 * below 10 and 404 (x 0.16) once it is above 0 (verified from the words; the models' roles inferred). */
#include "ui_draw.h"
#include "hud.h"
#include "screen.h"
#include "save_list.h"

typedef struct { unsigned char c[4]; } Rgba;   /* a 4-byte copy of the colour (the game copies it with lwl/lwr) */
/* hud_lerp_colour with its float (the amount) as the FOURTH parameter, after the object: the match needs that argument order (verified: the
 * float first, last and in other places all schedule differently); hud.h declares it first; the ABI passes both alike. */
typedef void (*LerpColourFn)(unsigned char *from, unsigned char *to, int object, float amount, int pulse, int update_sprite, unsigned char *out);
#define lerp_colour(amount, from, to, object, pulse, update, out) ((LerpColourFn)hud_lerp_colour)(from, to, object, amount, pulse, update, out)

void audio_sliders_draw(void)
{
    RwMatrix place;
    Rgba colour;
    Rgba dim;
    RwV3d right_axis;
    RwV3d up_axis;
    RwV3d *axis;
    signed char *mode;
    int i;
    int volume;

    ui_camera_begin(0, 0, 0, 1, 1);
    matrix_identity(&place);
    colour = *(Rgba *)slider_tick_colour;
    dim = *(Rgba *)slider_tick_colour_dim;
    place.pos.x = 0.1f;
    place.pos.y = -0.002f;
    place.pos.z = -0.44f;
    lerp_colour(-1.0f, dim.c, dim.c, 365, 0, 1, 0);
    if (menu_block.sound.row == 0) {
        volume = menu_block.sound.other;
    } else {
        lerp_colour(-1.0f, colour.c, colour.c, 365, 0, 1, 0);
        volume = menu_block.sound.level;
    }
    if (menu_block.sound.row == 0)
        mode = &menu_block.sound.level;
    else
        mode = &menu_block.sound.other;
    for (i = 0; i < 10; i++) {
        if (i >= volume)
            ui_model_render(&place, MODEL_CLUMP(366), 1);
        else
            ui_model_render(&place, MODEL_CLUMP(365), 1);
        place.pos.x += 0.008f;
    }
    matrix_identity(&place);
    axis = &right_axis;
    right_axis.x = 0.0f;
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
    place.pos.z = -0.44f;
    if (menu_block.sound.row == 0) {
        place.pos.y = -0.144f;
        if (*mode < 2) {
            place.pos.x = 0.045f;
            ui_model_render(&place, MODEL_CLUMP(403), 1);
        }
        if (*mode > 0) {
            place.pos.x = -0.009f;
            ui_model_render(&place, MODEL_CLUMP(404), 1);
        }
    }
    if (menu_block.sound.row == 1) {
        place.pos.y = -0.178f;
        if (volume < 10) {
            place.pos.x = 0.045f;
            ui_model_render(&place, MODEL_CLUMP(403), 1);
        }
        if (volume > 0) {
            place.pos.x = 0.16f;
            ui_model_render(&place, MODEL_CLUMP(404), 1);
        }
    }
    hud_end();
}
