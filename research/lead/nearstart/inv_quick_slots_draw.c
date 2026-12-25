/* inv_quick_slots_draw 0x16b338: a near match, not in src/ (2026-12-24): 3 instructions, with the game's compiler and written
 * plainly (src/ has a stranger text 2 words off): the constant step's `lui s4` stands before the first call, after it in the
 * original, and the loop's counter takes its place. */
#define BUILT_AS_CXX
#include "ui_draw.h"
#include "ingame_menu.h"
#include "inventory.h"

OWN(0x40fcc8, unsigned char text_colour_bright[4]);
OWN(0x40fcc0, unsigned char text_colour_dim[4]);

void inv_quick_slots_draw(MenuView *view)
{
    int i; int y; int dy; int *tab; char **label; MenuPageText *p; font_current = 0; text_set_clip(10, 10, 438, 630); dy = -0x180000; y = 0xac0000; label = quick_slot_empty_labels; tab = (int *)item_table; for (i = 0; i < 3; i++) { if (tab[80 + i] < 0) { text_from_fb_x(200, y >> 16); text_layout(*label, 0, 0, 0, 0, 1.2f); } label++; y += dy; } ui_model_render(view, MODEL_CLUMP(414), 1); for (i = 0; menu_quick_slot_texts[i].text != 0; i++) { text_set_colour(text_colour_bright); if (i <= 0) text_set_colour(text_colour_dim); text_from_fb_x(menu_quick_slot_texts[i].x, menu_quick_slot_texts[i].y); text_layout(menu_quick_slot_texts[i].text, 0, 0, 0, 0, 1.0f); }
}
