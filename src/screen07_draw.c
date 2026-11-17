/* screen07_draw 0x16e798: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the arrow axis is stored through a volatile local but reloaded through plain float views, which puts the 0.011f constant build after the three axis loads without moving the text_layout float moves out of their call delay slots).
 * The arrow axis is a volatile local so its three stores stay in the original's order; reading those fields through
 * plain float views keeps the reloads but lets the 0.011f constant be built after them (verified from the words).
 * Draws the control-scheme screen (screen 7): the controller diagram (model 370) at 1.2 scale, the load bar (333,
 * at
 * -0.05, -0.22), the label model (412) twice (0.7 scale at 0.174, 0.13; then 1.2 by 0.7 at -0.11), the title text (string 0x69ec), the help
 * strip (0x79f9, at 135, 405) and the scheme's name (string_lookup in the table at 0x3bda38, by the scheme in menu_block[5]); then,
 * turned a quarter, the arrows (403 to the right while the scheme is below 2, 404 to the left while it is above 0), and the 14 rows
 * (controls_rows_draw) (verified from the words; roles inferred). */
#include "ui_draw.h"
#include "hud.h"
#include "screen.h"
#include "strings.h"
#include "text.h"

typedef struct { unsigned char c[4]; } Rgba;   /* a 4-byte copy of the colour (the game copies it with lwl/lwr) */

void screen07_draw(void)
{
    RwMatrix place;
    Rgba colour = *(Rgba *)hud_ammo_colour;
    volatile RwV3d right_axis;   /* nudge: volatile keeps the three axis stores; the plain views below keep the
                                  * original's lwc1 reloads without pinning the 0.011f constant before them */
    RwV3d up_axis;
    float one = 1.0f;
    /* nudge: pins keep the arrow axis reloads in the original f2/f0/f1 order */
    register float rx asm("$f2");
    register float rz asm("$f0");
    register float ry asm("$f1");

    ui_camera_begin(0, 0, 0, 1, 1);
    matrix_identity(&place);
    place.right.x = 1.2f;
    place.up.y = 1.2f;
    place.pos.z = -0.44f;
    ui_model_render(&place, MODEL_CLUMP(370), 1);
    place.pos.x = -0.05f;
    place.pos.y = -0.22f;
    place.right.x = one;
    place.up.y = one;
    ui_model_render(&place, MODEL_CLUMP(333), 1);
    place.right.x = 0.7f;
    place.up.y = 0.7f;
    place.pos.x = 0.174f;
    place.pos.y = 0.13f;
    ui_model_render(&place, MODEL_CLUMP(412), 1);
    place.right.x = 1.2f;
    place.pos.x = -0.11f;
    ui_model_render(&place, MODEL_CLUMP(412), 1);
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    text_set_colour(colour.c);
    text_from_fb_x(55, 25);
    text_layout(strings_res + 0x69ec, 0, 0, 1, 0, one);
    text_from_fb_x(135, 405);
    text_layout(strings_res + 0x79f9, 0, 0, 1, 0, one);
    text_from_fb_x(480, 25);
    text_set_colour(colour.c);
    text_layout(string_lookup(controls_scheme_names, menu_block.brightness.level), 0, 0, 1, 0, one);
    matrix_identity(&place);
    right_axis.x = 0.0f;
    right_axis.y = -1.0f;
    right_axis.z = 0.0f;
    /* the stores below are the original's emission order (the scheduler keeps the order it is given here); the
     * matrix's rows are independent, so any order is the same behaviour */
    /* nudge: plain views of the volatile axis leave the constant build after these loads */
    rx = *(float *)&right_axis.x;
    rz = *(float *)&right_axis.z;
    ry = *(float *)&right_axis.y;
    up_axis.x = one;
    up_axis.y = 0.0f;
    place.right.x = rx;
    up_axis.z = 0.0f;
    place.right.z = rz;
    place.up.y = rz;
    place.right.y = ry;
    place.up.x = one;
    place.up.z = rz;
    place.pos.z = -0.44f;
    place.pos.y = 0.011f;
    if (menu_block.brightness.level < 2) {
        place.pos.x = 0.064f;
        ui_model_render(&place, MODEL_CLUMP(403), 1);
    }
    if (menu_block.brightness.level > 0) {
        place.pos.x = 0.185f;
        ui_model_render(&place, MODEL_CLUMP(404), 1);
    }
    hud_end();
    controls_rows_draw();
}
