/* hud_death_hide_objects 0x170738: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the fade step
 * is in a0 and its alpha in a1 (two pins), the comparison order it needed, and the RGBA word store from the entry
 * pointer with the three unchanged bytes re-read in the original's order).
 * Steps the fade of every colour entry of
 * the HUD objects 0x104-0x171: `current` moves toward `fade_to` by the
 * entry's step and, when it moved, the four bytes at record+4 (the RGBA the
 * entry points at) are rewritten with `current` as the alpha byte (verified;
 * the name is the port's).
 *
 * The write forms are the original's words: the four bytes go back through a
 * stack word (lwl/lwr, swl/swr) with the unchanged three read in this order
 * (4, 6, 5) and the record pointer read again for the store; `changed` is
 * cleared once per object, not per entry, as the original's flag is (it
 * re-stores an unchanged value); and the two pins only name the registers
 * the original's allocator gave these two values. */
#include "screen.h"

typedef struct { unsigned char c[4]; } Rgba;   /* the colour word the store copies */

void hud_death_hide_objects(void)
{
    int index;

    for (index = 0x104; index < 0x172; index++) {
        MenuModel *model = hud_object(index);
        int changed;
        int i;

        if (!model)
            continue;
        changed = 0;
        for (i = 0; i < 10; i++) {
            register int next asm("$4");        /* nudge: the original computes next in a0, current's register */
            register int alpha asm("$5");       /* nudge: and the step in a1 */

            if (model->colours[i].colour == 0)
                continue;
            if (model->colours[i].current < model->colours[i].fade_to) {
                alpha = model->colours[i].alpha;
                next = model->colours[i].current + alpha;
                changed = 1;
                model->colours[i].current = (next < model->colours[i].fade_to) ? next : model->colours[i].fade_to;
            } else if (model->colours[i].fade_to < model->colours[i].current) {
                alpha = model->colours[i].alpha;
                next = model->colours[i].current - alpha;
                changed = 1;
                model->colours[i].current = (model->colours[i].fade_to < next) ? next : model->colours[i].fade_to;
            }
            if (changed) {
                unsigned char *p = model->colours[i].colour + 4;
                Rgba t;

                t.c[0] = p[0];
                t.c[2] = p[2];
                t.c[1] = p[1];
                t.c[3] = model->colours[i].current;
                *(Rgba *)(model->colours[i].colour + 4) = t;
            }
        }
    }
}
