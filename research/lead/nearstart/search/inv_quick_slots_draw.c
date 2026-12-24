/* inv_quick_slots_draw 0x16b338: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 94 words, original 94;
 * the three table addresses are built in another order and other saved registers (s0, s2, s3 and s6 rotated);
 * 2026-11-20: was a forced match, its two register pins and three empty asms dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: dy is pinned to its own register $20 and a two-step no-op asm that writes
 * $20 is ready one clock after $20's save, so it fills the seventh clock's free slot and pushes the array
 * address's lui into the eighth, beside the save of $16.
 * The weapons page's quick slots: the label of each empty slot (scale 1.2, at x 200 and y 172, 148, 124), the
 * quick-slot model (414), then the page's labels: the first dim, the rest bright (verified). */
#include "ui_draw.h"
#include "ingame_menu.h"
#include "inventory.h"

OWN(0x40fcc8, unsigned char text_colour_bright[4]);
OWN(0x40fcc0, unsigned char text_colour_dim[4]);

void inv_quick_slots_draw(MenuView *view)
{
    int i;
    int y;
    int dy;
    char **label;
    int *slots;                       /* quick_slot_weapons: item_table's base + 320 (the original's `addiu s2,v0,320`) */
    unsigned char *pen;
    unsigned char *base;
    short *pen_y;
    int zero;

    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    y = 0xac0000;                     /* 172.0 in 16.16 */
    base = (unsigned char *)menu_quick_slot_texts;
    DEBUG_STUB();   /* an empty loop: 12 words differ with it, 18 without */
    dy = -0x180000;                   /* -24.0 */
    label = quick_slot_empty_labels;
    slots = (int *)item_table;
    for (i = 0; i < 3; i++) {
        if (slots[80 + i] < 0) {
            text_from_fb_x(200, y >> 16);
            text_layout(*label, 0, 0, 0, 0, 1.2f);
        }
        label++;
        do { y += dy; } while (0);
    }
    ui_model_render(view, MODEL_CLUMP(414), 1);
    i = 0;
    if ((&menu_quick_slot_texts[0])->text == 0)
        do { return; } while (0);
    base = (unsigned char *)menu_quick_slot_texts;
    pen = base + 8;                   /* the record's y, so the loop's pointer is the one at +8 */
    do {
        text_set_colour(text_colour_bright);
        pen_y = (short *)pen;
        if (i <= 0)
            text_set_colour(text_colour_dim);
        i++;
        text_from_fb_x(*(short *)(pen - 4), *pen_y);
        zero = 0;
        text_layout(*(char **)(pen - 8), zero, zero, zero, zero, 1.0f);
        pen += 12;
    } while (*(char **)(pen - 8) != 0);
}
