/* menu_models_start_clips 0x169e28: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Starts clip 0xa7 on each menu model
 * first..last, at mode 6, or 2 when `slow` is set (verified). */
#include "screen.h"

void menu_models_start_clips(int first, int last, int slow)
{
    if (last < first)
        return;
    do {
        anim_set_clip(&menu_model(first)->anim, 0xa7, slow ? 2 : 6);
        first++;
    } while (first <= last);
}
