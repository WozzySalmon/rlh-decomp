/* ingame_menu_tabs_draw 0x16a638: UNCHECKED (match_check.py: NO MATCH, 22 words differ, ours 136 words, original
 * 136; the tab index and the model-record base still take s3 and s4 where the original has s4 and s3, and the
 * label y load lacks the original's extra pointer copy).
 * The forced match's notes: the tab record stride is a register variable in s1, so the bottom loop test's address
 * reuses s1 (the dead stride) where a plain 224
 * constant could not, and the entry test is a separate guard before a for (;;) loop with one combined break test.
 * The in-game menu's tab bar: each tab's model and label, bright when it is the
 * current page's tab (automap 0, combine / items / weapons 1, goals / journal 2) and dim otherwise; the models
 * after the third (the L1 / R1 buttons) are bright (verified from the disassembly). */
#include "ui_draw.h"
#include "ingame_menu.h"

OWN(0x40fcc0, unsigned char text_colour_dim[4]);
OWN(0x40fcc8, unsigned char text_colour_bright[4]);

void ingame_menu_tabs_draw(MenuView *view)
{
    int i;

    int stride;

    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    i = 0;
    if (menu_tab_models[0].model == 0 || menu_tab_texts[0].text == 0)
        return;
    for (; ; ) {
        ModelRecord *rec;
        text_set_colour(text_colour_bright);
        if (i < 3) {
            { int n = 224;
              menu_model_alpha_fade(((MenuPageModel *)((char *)menu_tab_models + i * n))->model, -1, 25); }

            switch (view->page) {
            case 0:
                if (i == 0)
                    break;
                goto dim;
            case 1:
            case 2:
            case 3:
                if (i == 1)
                    break;
            dim:
                { int n = 224; menu_model_alpha_fade(((MenuPageModel *)((char *)menu_tab_models + i * n))->model, 64, 25); }
                text_set_colour(text_colour_dim);
                break;
            case 4:
            case 5:
                if (i == 2)
                    break;
                { int n = 224; menu_model_alpha_fade(((MenuPageModel *)((char *)menu_tab_models + i * n))->model, 64, 25); }
                text_set_colour(text_colour_dim);
                break;
            }
        }
        stride = 224;
        rec = model_records + ((MenuPageModel *)((char *)menu_tab_models + i * stride))->model;
        ui_model_render(view, rec->clump, 1);
        { unsigned short off = i * 12;
          char *base = (char *)menu_tab_texts;
          MenuPageText *p;
          MenuPageText *q;
          i++;
          p = (MenuPageText *)((int)base + (int)(off + 4) - 4); /* +4/-4 gives the add's operand order */
          q = p;
          text_from_fb_x(p->x, q->y);
          text_layout(*(char **)(base + off), 0, 0, 0, 0, 1.0f); }
        if (((MenuPageModel *)((char *)menu_tab_models + i * stride))->model == 0
            || menu_tab_texts[i].text == 0)
            break;
    }
}
