/* menu_models_update 0x169e98: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * One animation update of each menu model
 * first..last (the root motion it reports is discarded; verified). */
#include "screen.h"
#include "anim.h"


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
