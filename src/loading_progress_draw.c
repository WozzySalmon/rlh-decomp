/* loading_progress_draw 0x1b67a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Draws the loading bar for step of total (inferred): nothing while the level being loaded is
 * 0x4a, and nothing when step is the one drawn last unless it is the total. Otherwise (verified from the disassembly) it starts a frame,
 * sets render states 10, 11 and 14, and when total is not 0 draws the bar's outline (127,402 to 385,411) and a fill from x 128 to
 * 128 + step * 256 / total (at most 385) between y 403 and 410, remembers step (only in that case) and applies the brightness. */
#include "level_data.h"
#include "ui_draw.h"
#include "renderware.h"

OWN(0x41048c, unsigned int level_requested);   /* the level number being loaded (path.h's) */
OWN(0x41049c, int loading_progress_last);      /* the step drawn last (inferred) */

void loading_progress_draw(int step, int total)
{
    BarColour fill;
    BarColour outline;
    float right;
    int limit;

    if (level_requested == 74)
        return;
    if (step == loading_progress_last && step != total)
        return;
    view_start_frame(0);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDZERO);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    if (total != 0) {
        fill = loading_bar_fill_colour;
        limit = 384;
        outline = loading_bar_outline_colour;
        right = (float)(step << 8) / (float)total + 128.0f;
        if (limit < (int)right)
            right = 385.0f;
        screen_rect_outline(127, 402, 385, 411, &outline);
        screen_rect_fill_lines(128, 403, (int)right, 410, &fill);
        loading_progress_last = step;
    }
    brightness_apply(0, 0);
}
