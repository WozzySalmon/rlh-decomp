/* ingame_menu_goals_tab_draw 0x16b0e8: UNCHECKED (match_check.py: NO MATCH, 139 words differ, ours 145 words, original 147; the code is the same but GCC keeps the model tables' high parts in different saved registers and the first lui is scheduled apart). The goals page: its models (the first two fade to 0x40, the third to full; models 0x194 and
 * 0x17f are drawn at their own places on an identity matrix, the others on the view), then the labels: the first dim, the rest
 * bright (verified from the words, as ingame_menu_journal_tab_draw). The goals page's lists are the 80th model and the 72nd text of the automap page's
 * tables (the pages' tables are one array: 20 models and 6 texts of 12 bytes apart; the game indexes it so). */
#include "ui_draw.h"
#include "ingame_menu.h"

/* The two label colours are this file's own gp-relative data here (the game reaches them as addiu a0,gp). */
OWN(0x40fcc8, unsigned char text_colour_bright[4]);
OWN(0x40fcc0, unsigned char text_colour_dim[4]);
OWN(0x410410, unsigned char font_current);     /* the in-loop store is gp-relative */

static __inline__ MenuPageModel *page_models(int page)
{
    return &menu_automap_models[page * 20];
}

#define GOALS_MODEL(i) (page_models(4)[i].model)

void ingame_menu_goals_tab_draw(MenuView *view)
{
    RwMatrix place;
    int i = 0;
    MenuPageText *line;

    matrix_identity(&place);
    if (GOALS_MODEL(0) != 0) {
        do {
            int id;

            if (i < 2)
                menu_model_alpha_fade(GOALS_MODEL(i), 64, 25);
            else if (i == 2)
                menu_model_alpha_fade(GOALS_MODEL(2), -1, 25);
            id = GOALS_MODEL(i);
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
        } while (GOALS_MODEL(i) != 0);
    }
    if (menu_automap_texts[72].text == 0)
        return;
    i = 0;
    font_current_abs = 0;
    line = &menu_automap_texts[72];
    do {
        text_set_clip(10, 10, 438, 630);
        text_set_colour(text_colour_bright);
        if (i <= 0)
            text_set_colour(text_colour_dim);
        i++;
        text_from_fb_x(line->x, line->y);
        text_layout(line->text, 0, 0, 0, 1.0f, 0);
        line++;
        font_current = 0;
    } while (line->text != 0);
}
