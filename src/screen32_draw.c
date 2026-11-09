/* screen32_draw 0x1695a0: the main menu: fades its three label models (326 to 328) toward alpha 64 unless picked, draws them and model 329, and, while menu_labels_shown, the three labels (the picked one at its flash alpha, the others at 64), then the overlay pass ends. */
#include "ui_draw.h"

void screen32_draw(void)
{
    RwMatrix place;
    unsigned int colour_word;
    unsigned char *colour = (unsigned char *)&colour_word;

    ui_camera_begin(0, 0, 0, 1, 1);
    matrix_identity(&place);
    place.pos.z = -0.4f;
    menu_model_alpha_fade(326, menu_row ? 64 : -1, 25);
    menu_model_alpha_fade(327, (menu_row ^ 1) ? 64 : -1, 25);
    menu_model_alpha_fade(328, (menu_row ^ 2) ? 64 : -1, 25);
    ui_model_render(&place, MODEL_CLUMP(326), 1);
    ui_model_render(&place, MODEL_CLUMP(327), 1);
    ui_model_render(&place, MODEL_CLUMP(328), 1);
    ui_model_render(&place, MODEL_CLUMP(329), 1);
    if (menu_labels_shown) {
        int alpha;

        font_current = 0;
        text_set_clip(10, 10, 438, 630);
        colour_word = *(unsigned int *)menu_label_colour;
        alpha = 64;
        if (menu_row == 0)
            alpha = hud_weapon_flash(326);
        colour[3] = alpha;
        text_set_colour(colour);
        text_from_fb_x(258, 231);
        text_layout(strings_res + 31144, 0, 0, 1, 0, 1.0f);
        alpha = 64;
        if (menu_row == 1)
            alpha = hud_weapon_flash(327);
        colour[3] = alpha;
        text_set_colour(colour);
        text_from_fb_x(253, 272);
        text_layout(strings_res + 31153, 0, 0, 1, 0, 1.0f);
        alpha = 64;
        if (menu_row == 2)
            alpha = hud_weapon_flash(328);
        colour[3] = alpha;
        text_set_colour(colour);
        text_from_fb_x(272, 313);
        text_layout(strings_res + 31163, 0, 0, 1, 0, 1.0f);
    }
    hud_end();
}
