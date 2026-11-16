/* ingame_menu_combine_tab_draw 0x16a9a0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since
 * the model and label tables are one table of 20-model and 18-line pages reached from
 * menu_automap_models/menu_automap_texts with the page offset kept as a load displacement, the labels walk from
 * each line's y (reads at -8/-4/0), the fade's argument is written 'choice == 1 ? -1 : 64' (movn), and the model's
 * record goes through a ModelRecord * local).
 * The combine page: its models (the Yes button, model 0x169, fades to full
 * when the choice is 1 and No, 0x16a, when it is 0, else 0x40), the page's own draw, then the labels: with no choice
 * the first three are dim, else the chosen one of the first two and the third are bright (verified). */
#include "ui_draw.h"
#include "ingame_menu.h"

OWN(0x40fcc0, unsigned char text_colour_dim[4]);
OWN(0x40fcc8, unsigned char text_colour_bright[4]);

void ingame_menu_combine_tab_draw(MenuView *view)
{
    int i = 0;
    MenuPageModel *m;
    unsigned char *pen;

    /* The pages' model lists are one table of 20-record pages: menu_combine_models is its second page. */
    if (menu_automap_models[20].model != 0) {
        do {
            ModelRecord *record;

            m = &menu_automap_models[i];
            if (m[20].model == 0x169)
                menu_model_alpha_fade(0x169, view->choice == 1 ? -1 : 64, 25);
            if (m[20].model == 0x16a)
                menu_model_alpha_fade(0x16a, view->choice == 0 ? -1 : 64, 25);
            record = &model_records[m[20].model];
            ui_model_render(view, record->clump, 1);
            i++;
        } while ((&menu_automap_models[i])[20].model != 0);
    }
    inventory_combine_page_draw();
    i = 0;
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    /* The pages' labels are one table of 18-line pages: menu_combine_texts is its second page. */
    if (menu_automap_texts[18].text == 0)
        return;
    /* Each line is 12 bytes, text at -8, x at -4 and y at 0: the walk starts at the first line's y. */
    pen = (unsigned char *)menu_automap_texts + 224;
    do {
        text_set_colour(text_colour_bright);
        if (i < 3) {
            if (view->choice < 0)
                text_set_colour(text_colour_dim);
            else if (i < 2 && i != view->choice)
                text_set_colour(text_colour_dim);
        }
        i++;
        text_from_fb_x(*(short *)(pen - 4), *(short *)pen);
        text_layout(*(char **)(pen - 8), 0, 0, 0, 0, 1.0f);
        pen += 12;
    } while (*(char **)(pen - 8) != 0);
}
