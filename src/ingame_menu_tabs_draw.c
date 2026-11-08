/* ingame_menu_tabs_draw 0x16a638: the in-game menu's tab bar: each tab's model and label, bright when it is the
 * current page's tab (automap 0, combine / items / weapons 1, goals / journal 2) and dim otherwise; the models
 * after the third (the L1 / R1 buttons) are bright (verified from the disassembly). */
#include "ui_draw.h"
#include "ingame_menu.h"

void ingame_menu_tabs_draw(MenuView *view)
{
    int i = 0;

    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    if (menu_tab_models[0].model == 0 || menu_tab_texts[0].text == 0)
        return;
    do {
        text_set_colour(text_colour_bright);
        if (i < 3) {
            int dim = 0;

            menu_model_alpha_fade(menu_tab_models[i].model, -1, 25);
            switch (view->page) {
            case 0:
                dim = (i != 0);
                break;
            case 1:
            case 2:
            case 3:
                dim = (i != 1);
                break;
            case 4:
            case 5:
                dim = (i != 2);
                break;
            }
            if (dim) {
                menu_model_alpha_fade(menu_tab_models[i].model, 64, 25);
                text_set_colour(text_colour_dim);
            }
        }
        ui_model_render(view, MODEL_CLUMP(menu_tab_models[i].model), 1);
        text_from_fb_x(menu_tab_texts[i].x, menu_tab_texts[i].y);
        text_layout(menu_tab_texts[i].text, 0, 0, 0, 1.0f, 0);
        i++;
    } while (menu_tab_models[i].model != 0 && menu_tab_texts[i].text != 0);
}
