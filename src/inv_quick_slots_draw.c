/* inv_quick_slots_draw 0x16b338: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since dy is
 * pinned to its own register $20 and a two-step no-op asm that writes $20 is ready one clock after $20's save, so
 * it fills the seventh clock's free slot and pushes the array address's lui into the eighth, beside the save of
 * $16).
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
    /* nudge: the pen's 16.16 y stays in $16 from the first statement on, as in the original. */
    register int y asm("$16");
    /* nudge: dy keeps $20, its register in the original, so the no-op asm below can write it: $20 is saved at
     * the fourth clock, so that asm is ready one clock after that and takes the seventh clock's free slot,
     * which puts the address's `lui` beside the save of $16 (the original's place) instead of $17's. */
    register int dy asm("$20");
    char **label;
    int *slots;                       /* quick_slot_weapons: item_table's base + 320 (the original's `addiu s2,v0,320`) */
    unsigned char *pen;
    unsigned char *base;
    short *pen_y;
    int zero;
    int e;

    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    y = 0xac0000;                     /* 172.0 in 16.16 */
    /* nudge: taking the array's address here, before the first call, puts its `lui` where the original has it;
     * the code's own assignment is the one after the test below. */
    base = (unsigned char *)menu_quick_slot_texts;
    /* nudge: the item and label bases and the counter stay after the first call (as in the original) only with
     * this barrier; without it the scheduler hoists them above it. */
    /* nudge: these two write no code; dy's value is set for real below, and e only feeds the barrier. */
    asm("" : "=r"(dy));
    asm("" : "=r"(e) : "r"(dy));
    do { asm volatile("" : : "r"(e) : "memory"); } while (0);
    dy = -0x180000;                   /* -24.0 */
    label = quick_slot_empty_labels;
    slots = (int *)item_table;
    for (i = 0; i < 3; i++) {
        if (slots[80 + i] < 0) {
            text_from_fb_x(200, y >> 16);
            text_layout(*label, 0, 0, 0, 0, 1.2f);
        }
        label++;
        y += dy;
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
