/* hud_death_hide_objects 0x170738: byte for byte the original's (match_check.py: MATCH, 2026-11-20, since next and
 * alpha are written as field expressions instead of named locals).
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
 * re-stores an unchanged value). Writing `next` and `alpha` out as field expressions instead of named locals
 * keeps the fade step in a1 and the other loop values in the original's registers (verified: match_check). */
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
            if (model->colours[i].colour == 0)
                continue;
            if (model->colours[i].current < model->colours[i].fade_to) {
                changed = 1;
                model->colours[i].current =
                    (model->colours[i].current + model->colours[i].alpha < model->colours[i].fade_to)
                    ? model->colours[i].current + model->colours[i].alpha : model->colours[i].fade_to;
            } else if (model->colours[i].fade_to < model->colours[i].current) {
                changed = 1;
                model->colours[i].current =
                    (model->colours[i].fade_to < model->colours[i].current - model->colours[i].alpha)
                    ? model->colours[i].current - model->colours[i].alpha : model->colours[i].fade_to;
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
