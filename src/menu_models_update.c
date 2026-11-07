/* menu_models_update 0x169e98: one animation update of each menu model
 * first..last (the root motion it reports is discarded; verified). */
#include "screen.h"

void anim_update(AnimState *anim, RwV3d *moved, unsigned char *report);   /* 0x1c0ad8 */

void menu_models_update(int first, int last)
{
    RwV3d moved;
    unsigned char report[16];

    if (last < first)
        return;
    do {
        anim_update(&menu_model(first)->anim, &moved, report);
        first++;
    } while (first <= last);
}
