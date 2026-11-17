/* ingame_menu_tabs_draw 0x16a638: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the tab record stride is a register variable in s1, so the bottom loop test's address reuses s1 (the dead stride) where a plain 224 constant could not, and the entry test is a separate guard before a for (;;) loop with one combined break test).
 * The in-game menu's tab bar: each tab's model and label, bright when it is the
 * current page's tab (automap 0, combine / items / weapons 1, goals / journal 2) and dim otherwise; the models
 * after the third (the L1 / R1 buttons) are bright (verified from the disassembly). */
#include "ui_draw.h"
#include "ingame_menu.h"

OWN(0x40fcc0, unsigned char text_colour_dim[4]);
OWN(0x40fcc8, unsigned char text_colour_bright[4]);

void ingame_menu_tabs_draw(MenuView *view)
{
    register int i asm("$20");   /* nudge: original keeps the tab index in s4 */

    register MenuPageModel *models asm("$18"); /* nudge: original keeps the model base copy in s2 */

    register int stride asm("$17"); /* nudge: the tab record stride lives in s1 */

    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    i = 0;
    if (menu_tab_models[0].model == 0 || menu_tab_texts[0].text == 0)
        return;
    for (; ; ) {
        ModelRecord *rec;
        text_set_colour(text_colour_bright);
        if (i < 3) {
            { register int n asm("$2") = 224; /* nudge: original keeps 224 in v0 */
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
                { register int n asm("$2") = 224; /* nudge: original keeps 224 in v0 */ menu_model_alpha_fade(((MenuPageModel *)((char *)menu_tab_models + i * n))->model, 64, 25); }
                text_set_colour(text_colour_dim);
                break;
            case 4:
            case 5:
                if (i == 2)
                    break;
                { register int n asm("$2") = 224; /* nudge: original keeps 224 in v0 */ menu_model_alpha_fade(((MenuPageModel *)((char *)menu_tab_models + i * n))->model, 64, 25); }
                text_set_colour(text_colour_dim);
                break;
            }
        }
        stride = 224;
        models = menu_tab_models;
        rec = model_records + ((MenuPageModel *)((char *)models + i * stride))->model;
        ui_model_render(view, rec->clump, 1);
        { int off = i * 12;
          char *base = (char *)menu_tab_texts;
          register MenuPageText *p asm("$2");
          register MenuPageText *q asm("$3");
          i++;
          p = (MenuPageText *)((int)base + (int)(off + 4) - 4); /* nudge: +4/-4 flips the add's operand order */
          asm("" : "=r"(q) : "0"(p)); /* nudge: second pointer for the y load */
          asm volatile("" : : "r"(p), "r"(q));
          text_from_fb_x(p->x, q->y);
          asm("" : "=r"(off) : "0"(off)); /* nudge: rebuild the label address after the call */
          text_layout(*(char **)(base + off), 0, 0, 0, 0, 1.0f); }
        if (((MenuPageModel *)((char *)menu_tab_models + i * stride))->model == 0
            || menu_tab_texts[i].text == 0)
            break;
    }
}
