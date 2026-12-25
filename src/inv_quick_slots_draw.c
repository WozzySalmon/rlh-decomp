/* inv_quick_slots_draw 0x16b338: MATCH (match_check.py).
 * The weapons page's quick slots: the label of each empty slot (scale 1.2, at x 200 and y 172, 148, 124), the
 * quick-slot model (414), then the page's labels: the first dim, the rest bright (verified).
 * i is set before the call, not in the `for`: the loop's top then follows the call at once, which costs the compiler
 * an issue slot there (verified: nothing else gives the order of the instructions before the call). */
#include "ui_draw.h"
#include "ingame_menu.h"
#include "inventory.h"

OWN(0x40fcc8, unsigned char text_colour_bright[4]);
OWN(0x40fcc0, unsigned char text_colour_dim[4]);

void inv_quick_slots_draw(MenuView *view)
{
    int i;

    i = 0;
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    for (; i < 3; i++) {
        if (((struct ItemAndWeaponTables *)item_table)->class_slots[i] < 0) {
            text_from_fb_x(200, 172 - i * 24);
            text_layout(quick_slot_empty_labels[i], 0, 0, 0, 0, 1.2f);
        }
    }
    ui_model_render(view, MODEL_CLUMP(414), 1);
    for (i = 0; menu_quick_slot_texts[i].text != 0; i++) {
        text_set_colour(text_colour_bright);
        if (i <= 0)
            text_set_colour(text_colour_dim);
        text_from_fb_x(menu_quick_slot_texts[i].x, menu_quick_slot_texts[i].y);
        text_layout(menu_quick_slot_texts[i].text, 0, 0, 0, 0, 1.0f);
    }
}
