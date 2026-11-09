/* screen43_draw 0x17a960: draws the keypad puzzle: the six keypad models
 * (groups 425, 424, 416, 418, 420, 422), a digit model for each digit
 * entered so far, last digit first, moving left, and the prompt text
 * (verified from the disassembly; roles inferred). */
#include "ui_draw.h"
#include "hud.h"
#include "keypad.h"

void screen43_draw(void)
{
    struct { unsigned char c[4]; } colour;
    int digit_models[5] = { 0, 423, 419, 417, 421 };   /* the model group of digits 0 to 4 (verified bytes) */
    unsigned int rest;
    int index = 0;

    colour = *(typeof(colour) *)keypad_text_colour;
    keypad.matrix.pos.x = 0.0f;
    keypad.matrix.pos.y = 0.0f;
    rest = keypad.entered;
    ui_camera_begin(0, 0, 0, 1, 1);
    ui_model_render(&keypad.matrix, model_groups[425].clump, 0);
    ui_model_render(&keypad.matrix, model_groups[424].clump, 0);
    ui_model_render(&keypad.matrix, model_groups[416].clump, 0);
    ui_model_render(&keypad.matrix, model_groups[418].clump, 0);
    ui_model_render(&keypad.matrix, model_groups[420].clump, 0);
    ui_model_render(&keypad.matrix, model_groups[422].clump, 0);
    if (rest) {
        do {
            unsigned int digit = rest % 10;

            rest = rest / 10;
            keypad.matrix.pos.y = 0.127f;
            keypad.matrix.pos.x = 0.09f - (float)index * 0.045f;
            index++;
            ui_model_render(&keypad.matrix, model_groups[digit_models[digit]].clump, 0);
        } while (rest);
    }
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    text_set_colour(colour.c);
    text_from_fb_x(200, 130);
    text_layout(strings_res + 0x69cb, 0, 0, 1, 0, 1.0f);
    hud_end();
}
