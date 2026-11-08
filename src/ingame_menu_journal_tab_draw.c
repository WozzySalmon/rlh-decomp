/* ingame_menu_journal_tab_draw 0x16ae98: the journal page: its models (the first two fade to 0x40, the third to full; models
 * 0x194 and 0x17f are drawn at their own places on an identity matrix, the others on the view), then the labels: the first
 * dim, the rest bright (verified from the disassembly). */
#include "ui_draw.h"
#include "ingame_menu.h"

void ingame_menu_journal_tab_draw(MenuView *view)
{
    RwMatrix place;
    int i = 0;
    MenuPageText *line;

    matrix_identity(&place);
    if (menu_journal_models[0].model != 0) {
        do {
            int id;

            if (i < 2)
                menu_model_alpha_fade(menu_journal_models[i].model, 64, 25);
            else if (i == 2)
                menu_model_alpha_fade(menu_journal_models[2].model, -1, 25);
            id = menu_journal_models[i].model;
            if (id == 0x194) {
                place.pos.y = 0.07f;
                place.pos.z = -0.44f;
                ui_model_render(&place, MODEL_CLUMP(0x194), 1);
            } else if (id == 0x17f) {
                place.pos.x = -0.055f;
                place.right.x = 1.22f;
                place.pos.y = 0.0f;
                ui_model_render(&place, MODEL_CLUMP(0x17f), 1);
            } else {
                ui_model_render(view, MODEL_CLUMP(id), 1);
            }
            i++;
        } while (menu_journal_models[i].model != 0);
    }
    if (menu_journal_texts[0].text == 0)
        return;
    i = 0;
    line = menu_journal_texts;
    do {
        font_current = 0;
        text_set_clip(10, 10, 438, 630);
        text_set_colour(text_colour_bright);
        if (i <= 0)
            text_set_colour(text_colour_dim);
        i++;
        text_from_fb_x(line->x, line->y);
        text_layout(line->text, 0, 0, 0, 1.0f, 0);
        line++;
    } while (line->text != 0);
}
