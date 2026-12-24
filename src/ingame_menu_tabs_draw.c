/* ingame_menu_tabs_draw 0x16a638: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is a
 * plain loop over the tabs, and the label's x and y are whole numbers handed to a function that takes shorts).
 * The in-game menu's tab bar: each tab's model and label, bright when it is the current page's tab (automap 0,
 * combine / items / weapons 1, goals / journal 2) and dim otherwise; the models after the third (the L1 / R1
 * buttons) are bright (verified from the disassembly). */
#include "ui_draw.h"
#include "ingame_menu.h"

OWN(0x40fcc0, unsigned char text_colour_dim[4]);
OWN(0x40fcc8, unsigned char text_colour_bright[4]);

static inline void text_draw(MenuPageText *text)
{
    text_from_fb_x(text->x, text->y);
    text_layout(text->text, 0, 0, 0, 0, 1.0f);
}

static inline void text_draw2(int i)
{
    text_from_fb_x(menu_tab_texts[i].x, menu_tab_texts[i].y);
    text_layout(menu_tab_texts[i].text, 0, 0, 0, 0, 1.0f);
}

void ingame_menu_tabs_draw(MenuView *view)
{
    int i;

    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    for (i = 0; menu_tab_models[i].model != 0 && menu_tab_texts[i].text != 0; i++) {
        text_set_colour(text_colour_bright);
        if (i < 3) {
            menu_model_alpha_fade(menu_tab_models[i].model, -1, 25);
            switch (view->page) {
            case 0:
                if (i != 0) {
                    menu_model_alpha_fade(menu_tab_models[i].model, 64, 25);
                    text_set_colour(text_colour_dim);
                }
                break;
            case 1:
            case 2:
            case 3:
                if (i != 1) {
                    menu_model_alpha_fade(menu_tab_models[i].model, 64, 25);
                    text_set_colour(text_colour_dim);
                }
                break;
            case 4:
            case 5:
                if (i != 2) {
                    menu_model_alpha_fade(menu_tab_models[i].model, 64, 25);
                    text_set_colour(text_colour_dim);
                }
                break;
            }
        }
        {
        ModelRecord *rec = &model_records[menu_tab_models[i].model];

        ui_model_render(view, rec->clump, 1);
        }
        text_from_fb_x(menu_tab_texts[i].x, menu_tab_texts[i].y);
        text_layout(menu_tab_texts[i].text, 0, 0, 0, 0, 1.0f);
    }
}
