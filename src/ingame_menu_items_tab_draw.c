/* ingame_menu_items_tab_draw 0x16ab98: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the
 * model page is read through a pointer temporary that keeps the 8960-byte offset in the load, the model loop is a
 * while over menu_page_models[2], and the two label colours are this file's gp data).
 * The items page: its models (the ninth, the other page's tab, fades to
 * 0x40), the item
 * list (inv_items_draw), then the labels: the first dim, the rest bright (verified). The pages' models are one
 * table of 20-record pages: this page starts 40 records into it, and the pointer form below keeps that page offset
 * in the load. The labels are the automap page's texts 36 lines on. */
#include "ui_draw.h"
#include "ingame_menu.h"

/* Reading the model through a pointer to record i keeps the page's 8960-byte offset in the load. */
#define ITEMS_MODEL(i) ({ MenuPageModel *p_ = menu_page_models[0] + (i); p_[40].model; })

/* The two label colours are this file's own gp-relative data here (the game reaches them as addiu a0,gp). */
OWN(0x40fcc8, unsigned char text_colour_bright[4]);
OWN(0x40fcc0, unsigned char text_colour_dim[4]);

void ingame_menu_items_tab_draw(MenuView *view)
{
    int i = 0;
    unsigned char *pen;

    while (menu_page_models[2][i].model != 0) {
        if (i == 8)
            menu_model_alpha_fade(menu_page_models[2][8].model, 64, 25);
        {
            ModelRecord *record = &model_records[ITEMS_MODEL(i)];
            ui_model_render(view, record->clump, 1);
        }
        i++;
    }
    inv_items_draw();
    i = 0;
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    if (menu_automap_texts[36].text == 0)
        return;
    pen = (unsigned char *)&menu_automap_texts[36] + 8;
    do {
        text_set_colour(text_colour_bright);
        if (i <= 0)
            text_set_colour(text_colour_dim);
        i++;
        text_from_fb_x(*(short *)(pen - 4), *(short *)pen);
        text_layout(*(char **)(pen - 8), 0, 0, 0, 0, 1.0f);
        pen += 12;
    } while (*(char **)(pen - 8) != 0);
}
