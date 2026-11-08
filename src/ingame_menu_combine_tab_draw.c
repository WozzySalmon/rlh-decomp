/* ingame_menu_combine_tab_draw 0x16a9a0: the combine page: its models (the Yes button, model 0x169, fades to full
 * when the choice is 1 and No, 0x16a, when it is 0, else 0x40), the page's own draw, then the labels: with no choice
 * the first three are dim, else the chosen one of the first two and the third are bright (verified). */
#include "ui_draw.h"
#include "ingame_menu.h"

void ingame_menu_combine_tab_draw(MenuView *view)
{
    int i = 0;
    MenuPageText *line;

    if (menu_combine_models[0].model != 0) {
        do {
            if (menu_combine_models[i].model == 0x169)
                menu_model_alpha_fade(0x169, view->choice != 1 ? 64 : -1, 25);
            if (menu_combine_models[i].model == 0x16a)
                menu_model_alpha_fade(0x16a, view->choice != 0 ? 64 : -1, 25);
            ui_model_render(view, MODEL_CLUMP(menu_combine_models[i].model), 1);
            i++;
        } while (menu_combine_models[i].model != 0);
    }
    inventory_combine_page_draw();
    i = 0;
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    if (menu_combine_texts[0].text == 0)
        return;
    line = menu_combine_texts;
    do {
        text_set_colour(text_colour_bright);
        if (i < 3) {
            if (view->choice < 0)
                text_set_colour(text_colour_dim);
            else if (i < 2 && i != view->choice)
                text_set_colour(text_colour_dim);
        }
        i++;
        text_from_fb_x(line->x, line->y);
        text_layout(line->text, 0, 0, 0, 1.0f, 0);
        line++;
    } while (line->text != 0);
}
