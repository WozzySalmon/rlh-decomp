/* screen07_draw 0x16e798: UNCHECKED (match_check.py: NO MATCH, 61 words differ, ours 193 words, original 195; the matrix and string draws match; the text_layout calls schedule the scale move (mov.s $f12) before the sixth-argument zero where the original has it after (in the jal delay slot), and the arrow matrix's axis vectors are propagated as constants where the original reloads the first from its stack slot). draws the control-scheme screen (screen 7): the controller diagram (model 370) at 1.2 scale, the load bar (333, at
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
    RwV3d right_axis;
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
    text_layout(strings_res + 0x69ec, 0, 0, 1, one, 0);
    text_from_fb_x(135, 405);
    text_layout(strings_res + 0x79f9, 0, 0, 1, one, 0);
    text_from_fb_x(480, 25);
    text_set_colour(colour.c);
    text_layout(string_lookup(controls_scheme_names, menu_block.brightness.level), 0, 0, 1, one, 0);
    matrix_identity(&place);
    right_axis.x = 0.0f;
    right_axis.y = -1.0f;
    right_axis.z = 0.0f;
    place.right.x = right_axis.x;
    place.right.y = right_axis.y;
    place.right.z = right_axis.z;
    up_axis.x = one;
    up_axis.y = 0.0f;
    up_axis.z = 0.0f;
    place.up.x = up_axis.x;
    place.up.y = up_axis.y;
    place.up.z = up_axis.z;
    place.pos.y = 0.011f;
    place.pos.z = -0.44f;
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
