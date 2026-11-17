/* inv_quick_slots_draw 0x16b338: the weapons page's quick slots: the label of each empty slot (scale 1.2, at x 200
 * and
 * y 172, 148, 124), the quick-slot model (414), then the page's labels: the first dim, the rest bright (verified). */
#include "ui_draw.h"
#include "ingame_menu.h"

void inv_quick_slots_draw(MenuView *view)
{
    int i;
    int y = 172;
    MenuPageText *line;

    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    for (i = 0; i < 3; i++) {
        if (quick_slot_weapons[i] < 0) {
            text_from_fb_x(200, y);
            text_layout(quick_slot_empty_labels[i], 0, 0, 0, 0, 1.2f);
        }
        y -= 24;
    }
    ui_model_render(view, MODEL_CLUMP(414), 1);
    i = 0;
    if (menu_quick_slot_texts[0].text == 0)
        return;
    line = menu_quick_slot_texts;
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
