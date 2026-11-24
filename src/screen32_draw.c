/* screen32_draw 0x1695a0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since screen.h's
 * menu_label_colour is AT_ABS, so its address is built in two registers as the original's is).
 * The main menu: fades its three label models (326 to 328) toward alpha 64 unless picked, draws them and model
 * 329, and, while main_menu_state.labels_shown, the three labels (the picked one at its flash alpha, the others at
 * 64), then the overlay pass ends.
 *
 * The write forms the original's words show (verified): the fade argument is `main_menu_state.row == N ? -1 : 64`,
 * which this compiler turns into `a1 = -1; movn a1, 64, (main_menu_state.row ^ N)`; the colour is a 4-byte struct
 * copy of menu_label_colour, so it comes out as lwl/lwr + swl/swr; each label's alpha is a ternary whose else is
 * the named dim (the original keeps that 64 in a callee-saved register and copies it into v0 before the store);
 * and the copy sits between font_current's store and text_set_clip's arguments, though its statement is written
 * before the call.
 *
 * This file matches only with include/screen.h's menu_label_colour declared AT_ABS (proposal in
 * build/pass2/r589/proposal/): the original builds that address with lui + addiu in two registers, and a plain
 * extern gives this compiler's one-register `la` instead. */
#include "ui_draw.h"

void screen32_draw(void)
{
    RwMatrix place;
    RwRGBA colour;
    int dim = 64;   /* the unpicked labels' alpha, the 64 the original keeps in a saved register */

    ui_camera_begin(0, 0, 0, 1, 1);
    matrix_identity(&place);
    place.pos.z = -0.4f;
    menu_model_alpha_fade(326, main_menu_state.row == 0 ? -1 : 64, 25);
    menu_model_alpha_fade(327, main_menu_state.row == 1 ? -1 : 64, 25);
    menu_model_alpha_fade(328, main_menu_state.row == 2 ? -1 : 64, 25);
    ui_model_render(&place, MODEL_CLUMP(326), 1);
    ui_model_render(&place, MODEL_CLUMP(327), 1);
    ui_model_render(&place, MODEL_CLUMP(328), 1);
    ui_model_render(&place, MODEL_CLUMP(329), 1);
    if (main_menu_state.labels_shown) {
        font_current = 0;
        colour = *(RwRGBA *)menu_label_colour;
        text_set_clip(10, 10, 438, 630);
        colour.alpha = main_menu_state.row == 0 ? hud_weapon_flash(326) : dim;
        text_set_colour((unsigned char *)&colour);
        text_from_fb_x(258, 231);
        text_layout(strings_res + 31144, 0, 0, 1, 0, 1.0f);
        colour.alpha = main_menu_state.row == 1 ? hud_weapon_flash(327) : dim;
        text_set_colour((unsigned char *)&colour);
        text_from_fb_x(253, 272);
        text_layout(strings_res + 31153, 0, 0, 1, 0, 1.0f);
        colour.alpha = main_menu_state.row == 2 ? hud_weapon_flash(328) : dim;
        text_set_colour((unsigned char *)&colour);
        text_from_fb_x(272, 313);
        text_layout(strings_res + 31163, 0, 0, 1, 0, 1.0f);
    }
    hud_end();
}
