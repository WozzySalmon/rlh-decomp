/* screen46_draw 0x17b5f0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the models are
 * read with MODEL_CLUMP (the record base 0x40 lower), the style tests are a switch (cases 1, 3, 4, in that order:
 * a compare tree), the panel's y is -0.136f, and the second choice's fade is written (zero ^ 1) == 0 ? -1 : 64,
 * which gives the original's movn).
 * Draws the memory-card message (screen 0x2e): the panel model (group 413), a second one (333) unless the prompt's
 * style is 0 or 2, the prompt's text, and by style the buttons: style 1 "Continue"; style 3 the two choice models
 * (groups 362 and 361, faded by which is picked) with their labels; style 4 a line chosen by whether the game
 * state is 0x4a; ends by turning a controller_state of 1 into 2 (verified from the disassembly; roles inferred).
 */
#include "ui_draw.h"
#include "hud.h"
#include "screen.h"

void screen46_draw(void)
{
    RwMatrix matrix;
    unsigned char colour[4];
    int style;

    ui_camera_begin(0, 0, 0, 1, 1);
    matrix_identity(&matrix);
    matrix.pos.z = -0.44f;
    ui_model_render(&matrix, MODEL_CLUMP(413), 1);
    style = card_prompt_state.style;
    if (style != 2 && style != 0) {
        matrix.pos.y = -0.136f;
        ui_model_render(&matrix, MODEL_CLUMP(333), 1);
    }
    text_colour(colour, 0);
    font_current = 0;
    text_set_clip(170, 180, 305, 635);
    text_set_colour(colour);
    text_layout(card_prompt_state.text, 1, 3, 1, 0, 1.0f);
    text_set_clip(320, 180, 340, 635);
    switch (card_prompt_state.style) {
    case 1:
        text_layout(strings_res + 0x6c2e, 1, 4, 1, 0, 1.0f);
        break;
    case 3:
        matrix.pos.x = -0.15f;
        matrix.pos.y = 0.025f;
        menu_model_alpha_fade(362, card_prompt_state.zero ? 64 : -1, 25);
        ui_model_render(&matrix, MODEL_CLUMP(362), 1);
        matrix.pos.x = -0.09f;
        menu_model_alpha_fade(361, (card_prompt_state.zero ^ 1) == 0 ? -1 : 64, 25);
        ui_model_render(&matrix, MODEL_CLUMP(361), 1);
        text_from_fb_x(250, 318);
        text_layout(strings_res + 0x79dd, 0, 0, 1, 0, 1.0f);
        text_set_clip(10, 10, 438, 630);
        text_from_fb_x(287, 275);
        text_layout(strings_res + 0x6dd3, 0, 0, 1, 0, 1.0f);
        text_from_fb_x(440, 275);
        text_layout(strings_res + 0x6dcf, 0, 0, 1, 0, 1.0f);
        break;
    case 4:
        if (game_state == 0x4a)
            text_layout(strings_res + 0x6c11, 1, 4, 1, 0, 1.0f);
        else
            text_layout(strings_res + 0x6bf6, 1, 4, 1, 0, 1.0f);
        break;
    }
    hud_end();
    if (controller_state == 1)
        controller_state = 2;
}
