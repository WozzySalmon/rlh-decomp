/* ingame_menu_weapons_tab_draw 0x16ad18: the weapons page: its models (the ninth, the other page's tab, fades to
 * 0x40),
 * the weapon carousel, and unless the quick slots are showing its labels: the first dim, the rest bright (verified). */
#include "ui_draw.h"
#include "ingame_menu.h"

void ingame_menu_weapons_tab_draw(MenuView *view)
{
    int i = 0;
    MenuPageText *line;

    if (menu_weapons_models[0].model != 0) {
        do {
            if (i == 8)
                menu_model_alpha_fade(menu_weapons_models[8].model, 64, 25);
            ui_model_render(view, MODEL_CLUMP(menu_weapons_models[i].model), 1);
            i++;
        } while (menu_weapons_models[i].model != 0);
    }
    inv_weapons_draw();
    if (inv_quick_slots_active())
        return;
    font_current = 0;
    i = 0;
    text_set_clip(10, 10, 438, 630);
    if (menu_weapons_texts[0].text == 0)
        return;
    line = menu_weapons_texts;
    do {
        text_set_colour(text_colour_bright);
        if (i <= 0)
            text_set_colour(text_colour_dim);
        i++;
        text_from_fb_x(line->x, line->y);
        text_layout(line->text, 0, 0, 0, 0, 1.0f);
        line++;
    } while (line->text != 0);
}
