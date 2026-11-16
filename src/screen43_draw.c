/* screen43_draw 0x17a960: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the digit table
 * initialised in a block starting after the matrix stores (the original's copy is emitted there), the colour
 * copied from a 4-byte Rgba, model_records for all seven clumps (offset 0x40 in the load), rest = rest / 10 after
 * the render call (gives the second divide's check), and a ModelRecord pointer before the loop's render (the clump
 * base in a1, the quotient in a3)).
 * Draws the keypad puzzle: the six keypad models
 * (groups 425, 424, 416, 418, 420, 422), a digit model for each digit
 * entered so far, last digit first, moving left, and the prompt text
 * (verified from the disassembly; roles inferred).
 * The digit table's block starts after the matrix stores because the original emits the table's
 * copy there, between the entered count and ui_camera_begin (verified: the 20 bytes' ldl/ldr copy). */
#include "ui_draw.h"
#include "hud.h"
#include "keypad.h"

typedef struct { unsigned char c[4]; } Rgba;   /* the 4-byte colour copy the game makes with lwl/lwr */

void screen43_draw(void)
{
    Rgba colour = *(Rgba *)keypad_text_colour;
    unsigned int rest;
    int index = 0;

    keypad.matrix.pos.x = 0.0f;
    keypad.matrix.pos.y = 0.0f;
    rest = keypad.entered;
    {
        int digit_models[5] = { 0, 423, 419, 417, 421 };   /* the model group of digits 0 to 4 (verified bytes) */

        ui_camera_begin(0, 0, 0, 1, 1);
        ui_model_render(&keypad.matrix, model_records[425].clump, 0);
        ui_model_render(&keypad.matrix, model_records[424].clump, 0);
        ui_model_render(&keypad.matrix, model_records[416].clump, 0);
        ui_model_render(&keypad.matrix, model_records[418].clump, 0);
        ui_model_render(&keypad.matrix, model_records[420].clump, 0);
        ui_model_render(&keypad.matrix, model_records[422].clump, 0);
        if (rest) {
            do {
                unsigned int digit = rest % 10;

                keypad.matrix.pos.y = 0.127f;
                keypad.matrix.pos.x = 0.09f - (float)index * 0.045f;
                index++;
                {
                    ModelRecord *record = &model_records[digit_models[digit]];

                    ui_model_render(&keypad.matrix, record->clump, 0);
                }
                rest = rest / 10;
            } while (rest);
        }
        font_current = 0;
        text_set_clip(10, 10, 438, 630);
        text_set_colour(colour.c);
        text_from_fb_x(200, 130);
        text_layout(strings_res + 0x69cb, 0, 0, 1, 0, 1.0f);
        hud_end();
    }
}
