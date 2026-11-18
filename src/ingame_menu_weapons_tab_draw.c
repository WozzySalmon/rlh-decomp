/* ingame_menu_weapons_tab_draw 0x16ad18: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since
 * the model loop and the clump index use one page-table base, the text base is built after the early return, and
 * the no-argument inv_weapons_draw call leaves the other callers registers alone).
 * The weapons page: its models (the ninth, the other page's tab, fades to
 * 0x40),
 * the weapon carousel, and unless the quick slots are showing its labels: the first dim, the rest bright (verified). */
#include "ui_draw.h"
#include "ingame_menu.h"

/* The text base is reached through a helper so it is built after the calls that can return early. */
static __inline__ MenuPageText *texts_base(void) { return menu_automap_texts; }
/* Reading the model through a pointer to record i keeps the page's 13440-byte offset in the load. */
#define WEAPONS_MODEL(i) ({ MenuPageModel *p_ = menu_page_models[0] + (i); p_[60].model; })

/* The two label colours are this file's own gp-relative data here (the game reaches them as addiu a0,gp). */
OWN(0x40fcc8, unsigned char text_colour_bright[4]);
OWN(0x40fcc0, unsigned char text_colour_dim[4]);

void ingame_menu_weapons_tab_draw(MenuView *view)
{
    int i = 0;
    unsigned char *pen;

    while (menu_page_models[3][i].model != 0) {
        if (i == 8)
            menu_model_alpha_fade(menu_page_models[3][8].model, 64, 25);
        {
            ModelRecord *record = &model_records[WEAPONS_MODEL(i)];
            ui_model_render(view, record->clump, 1);
        }
        i++;
    }
    inv_weapons_draw();
    /* The original passes the view to inv_quick_slots_active, which ignores it. */
    if (((int (*)(void *))inv_quick_slots_active)(view))
        return;
    font_current = 0;
    i = 0;
    text_set_clip(10, 10, 438, 630);
    if (texts_base()[54].text == 0)
        return;
    pen = (unsigned char *)&texts_base()[54] + 8;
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
