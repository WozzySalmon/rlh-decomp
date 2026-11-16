/* screen07_draw 0x16e798: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 195 words, original 195; the arrow matrix: the original loads x, z, y into f2/f0/f1 where ours loads x, y, z into f0/f1/f2, and it stores place.up.y/.z from that reloaded zero (swc1) where ours stores an immediate zero).
 * Was 29 before the arrow matrix's right axis became a volatile local, which brings out the original's reload of its
 * three stored fields, and before its stores were written in the original's emission order.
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
    volatile RwV3d right_axis;   /* volatile is a compiler nudge: the original stores the axis and then reloads its
                                  * three fields with lwc1 (0.0, -1.0, 0.0) instead of folding them into constants */
    RwV3d up_axis;
    float one = 1.0f;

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
    place.right.z = right_axis.z;
    place.right.y = right_axis.y;
    place.right.x = right_axis.x;
    place.pos.y = 0.011f;
    place.pos.z = -0.44f;
    up_axis.x = one;
    place.up.x = one;
    up_axis.y = 0.0f;
    up_axis.z = 0.0f;
    place.up.z = 0.0f;
    place.up.y = 0.0f;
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
