/* screen06_draw 0x16dbb8: byte for byte the original's (match_check.py: MATCH, 2026-11-08). The controls options screen (screen 6): the panel models (412, 413), the row markers (333 at -0.136 and
 * three more at -i * 0.034) and the cursor marker (332 at 0.068 - row * 0.034), the title, a footer that depends on the cursor row, then the three
 * rows in the ammo text's colour: the control scheme (its name from string_lookup), the vibration setting and the arm toggle, each as an
 * Off / On pair with "/" between: the cursor row's label at alpha 255 (else 64) and the chosen value at 255 on the cursor row, 155 off it
 * (the other at 64). Last the value marker on the cursor row, model 403 (x 0.04) for off and 404 for on (verified from the words; the models'
 * and texts' roles inferred). */
#include "ui_draw.h"
#include "hud.h"
#include "screen.h"
#include "strings.h"

typedef struct { unsigned char c[4]; } Rgba;   /* a 4-byte copy of the colour (the game copies it with lwl/lwr) */
/* text_layout with its float (the scale) as the LAST parameter: the original sets f12 after t0 (verified by screen05_draw's match; text.h
 * declares the float before the raster, which schedules the other way round; the ABI passes both alike). */
typedef char *(*TextLayoutFn)(char *text, int a1, int mode, int a3, void *raster, float scale);
#define layout(t, a1, m, a3, r, s) ((TextLayoutFn)text_layout)(t, a1, m, a3, r, s)

void screen06_draw(void)
{
    RwMatrix place;
    Rgba colour = *(Rgba *)hud_ammo_colour;
    RwV3d right_axis;
    RwV3d up_axis;
    RwV3d *axis;
    int i;
    int lit = 255;      /* kept in registers across the calls, as in the original */
    int mid = 155;
    int dim = 64;

    ui_camera_begin(0, 0, 0, 1, 1);
    matrix_identity(&place);
    place.pos.z = -0.44f;
    ui_model_render(&place, MODEL_CLUMP(412), 1);
    ui_model_render(&place, MODEL_CLUMP(413), 1);
    place.pos.y = -0.136f;
    ui_model_render(&place, MODEL_CLUMP(333), 1);
    for (i = 0; i < 3; i++) {
        place.pos.y = -((float)i * 0.034f);
        ui_model_render(&place, MODEL_CLUMP(333), 1);
    }
    place.pos.y = 0.068f - (float)menu_block.controls.row * 0.034f;
    ui_model_render(&place, MODEL_CLUMP(332), 1);
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    text_set_colour(colour.c);
    text_from_fb_x(240, 130);
    layout(strings_res + 0x6939, 0, 0, 1, 0, 1.0f);
    if (menu_block.controls.row == 0) {
        text_from_fb_x(250, 318);
        layout(strings_res + 0x79c3, 0, 0, 1, 0, 1.0f);
    } else {
        text_from_fb_x(200, 318);
        layout(strings_res + 0x79f9, 0, 0, 1, 0, 1.0f);
    }
    text_from_fb_x(200, 181);
    colour.c[3] = (menu_block.controls.row == 0) ? lit : dim;
    text_set_colour(colour.c);
    layout(strings_res + 0x69ec, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(470, 181);
    colour.c[3] = (menu_block.controls.row == 0) ? lit : dim;
    text_set_colour(colour.c);
    layout(string_lookup(controls_scheme_names, (unsigned char)pad_ports[0].unknown_1c0[0]), 0, 0, 1, 0, 1.0f);
    text_from_fb_x(200, 216);
    colour.c[3] = (menu_block.controls.row == 1) ? lit : dim;
    text_set_colour(colour.c);
    layout(strings_res + 0x69fc, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(460, 216);
    colour.c[3] = (menu_block.controls.row == 1) ? (menu_block.controls.vibration_off == 0 ? lit : dim) : (menu_block.controls.vibration_off == 0 ? mid : dim);
    text_set_colour(colour.c);
    layout(strings_res + 0x6a07, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(498, 216);
    colour.c[3] = (menu_block.controls.row == 1) ? lit : dim;
    text_set_colour(colour.c);
    layout(toggle_separator_text, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(510, 216);
    colour.c[3] = (menu_block.controls.row == 1) ? (menu_block.controls.vibration_off == 1 ? lit : dim) : (menu_block.controls.vibration_off == 1 ? mid : dim);
    text_set_colour(colour.c);
    layout(strings_res + 0x6a0a, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(200, 251);
    colour.c[3] = (menu_block.controls.row == 2) ? lit : dim;
    text_set_colour(colour.c);
    layout(strings_res + 0x6a0e, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(410, 251);
    colour.c[3] = (menu_block.controls.row == 2) ? (menu_block.controls.arm_toggle == 0 ? lit : dim) : (menu_block.controls.arm_toggle == 0 ? mid : dim);
    text_set_colour(colour.c);
    layout(strings_res + 0x6a18, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(467, 251);
    colour.c[3] = (menu_block.controls.row == 2) ? lit : dim;
    text_set_colour(colour.c);
    layout(toggle_separator_text, 0, 0, 1, 0, 1.0f);
    text_from_fb_x(480, 251);
    colour.c[3] = (menu_block.controls.row == 2) ? (menu_block.controls.arm_toggle == 1 ? lit : dim) : (menu_block.controls.arm_toggle == 1 ? mid : dim);
    text_set_colour(colour.c);
    layout(strings_res + 0x6a1d, 0, 0, 1, 0, 1.0f);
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
    place.pos.z = -0.43f;
    if (menu_block.controls.row == 1) {
        place.pos.y = -0.178f;
        if (menu_block.controls.vibration_off <= 0) {
            place.pos.x = 0.04f;
            ui_model_render(&place, MODEL_CLUMP(403), 1);
        } else {
            place.pos.x = 0.175f;
            ui_model_render(&place, MODEL_CLUMP(404), 1);
        }
    } else if (menu_block.controls.row == 2) {
        place.pos.y = -0.212f;
        if (menu_block.controls.arm_toggle <= 0) {
            place.pos.x = 0.04f;
            ui_model_render(&place, MODEL_CLUMP(403), 1);
        } else {
            place.pos.x = 0.141f;
            ui_model_render(&place, MODEL_CLUMP(404), 1);
        }
    }
    hud_end();
}
