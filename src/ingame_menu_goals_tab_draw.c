/* ingame_menu_goals_tab_draw 0x16b0e8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * pages are read through menu_page_models and the loop test assigns the page number (decomp-permuter)).
 * The goals page: its models (the first two fade to 0x40, the third to full; models 0x194 and
 * 0x17f are drawn at their own places on an identity matrix, the others on the view), then the labels: the first dim, the rest
 * bright (verified from the words, as ingame_menu_journal_tab_draw). The goals page's lists are the 80th model and the 72nd text of the automap page's
 * tables (the pages' tables are one array: 20 models and 6 texts of 12 bytes apart; the game indexes it so). The pen loop steps a
 * pointer 8 bytes into each 12-byte line record (verified from the words: the string loads at -8, x at -4 and y at 0 from it; a
 * pointer at the record itself makes this compiler step the biv without the game's -8/-4/0 offsets). The labels' font is cleared
 * once before the loop: the game's store in the loop's branch delay slot is the compiler's copy of it (verified: the body has none). */
#include "ui_draw.h"
#include "ingame_menu.h"

/* The two label colours are this file's own gp-relative data here (the game reaches them as addiu a0,gp). */
OWN(0x40fcc8, unsigned char text_colour_bright[4]);
OWN(0x40fcc0, unsigned char text_colour_dim[4]);

static __inline__ MenuPageModel *page_models(int page)
{
    return &menu_automap_models[page * 20];
}

#define GOALS_MODEL(i) ({ MenuPageModel *p_ = menu_page_models[0] + (i); p_[80].model; })

void ingame_menu_goals_tab_draw(MenuView *view)
{
    RwMatrix place;
    int page;   /* nudge: the goals page's number, assigned inside the loop test; it makes the bottom test's addu put
                 * index*224 first, as the original does (found by decomp-permuter, 2026-11-14) */
    int i = 0;
    unsigned char *pen;

    matrix_identity(&place);
    while (menu_page_models[page = 4][i].model != 0) {
        {
            int id;

            if (i < 2)
                menu_model_alpha_fade(GOALS_MODEL(i), 64, 25);
            else if (i == 2)
                menu_model_alpha_fade(menu_page_models[4][2].model, -1, 25);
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
                ui_model_render(view, (model_records + id)->clump, 1);
            }
            i++;
        }
    }
    i = 0;
    if (menu_automap_texts[72].text == 0)
        return;
    pen = (unsigned char *)&menu_automap_texts[72] + 8;
    do {
        font_current = 0;
        text_set_clip(10, 10, 438, 630);
        text_set_colour(text_colour_bright);
        if (i <= 0)
            text_set_colour(text_colour_dim);
        i++;
        text_from_fb_x(*(short *)(pen - 4), *(short *)pen);
        text_layout(*(char **)(pen - 8), 0, 0, 0, 0, 1.0f);
        pen += 12;
    } while (*(char **)(pen - 8) != 0);
}
