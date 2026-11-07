/* hud_death_hide_objects 0x170738: steps the fade of every colour entry of
 * the HUD objects 0x104-0x171: `current` moves toward `fade_to` by the
 * entry's step and, when it moved, is written to the alpha byte of the
 * colour record the entry points at (verified; the name is the port's). */
#include "screen.h"

void hud_death_hide_objects(void)
{
    int index;

    for (index = 0x104; index < 0x172; index++) {
        MenuModel *model = hud_object(index);
        int i;

        if (!model)
            continue;
        for (i = 0; i < 10; i++) {
            MenuModelColour *entry = &model->colours[i];
            int changed = 0;

            if (entry->colour == 0)
                continue;
            if (entry->current < entry->fade_to) {
                int next = entry->current + entry->alpha;

                changed = 1;
                entry->current = (next < entry->fade_to) ? next : entry->fade_to;
            } else if (entry->fade_to < entry->current) {
                int next = entry->current - entry->alpha;

                changed = 1;
                entry->current = (entry->fade_to < next) ? next : entry->fade_to;
            }
            if (changed)
                entry->colour[7] = entry->current;
        }
    }
}
