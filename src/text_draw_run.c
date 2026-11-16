/* text_draw_run 0x1b1c28: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the clip's edges
 * are read at their literal addresses, as text_align_width does).
 * Draws the characters of a run, or only lays them out when there is no raster,
 * glyph by glyph, from text up to end; first moves the pen's x by the mode (0 to the anchor, 1 ending at
 * it, 2 centred on it, 3 to the clip's left, 4 centred in the clip, 5 ending at the clip's right).
 * The original builds the clip edges' address (lui, then the load); text.h's AT form reads them gp-relative,
 * and AT_ABS there breaks text_layout and text_set_clip, so this file reads them by address (clean-up pass). */
#include "text.h"

#define TEXT_CLIP_LEFT_READ (*(short *)0x4103fa)    /* include/text.h: text_clip_left */
#define TEXT_CLIP_RIGHT_READ (*(short *)0x4103fe)   /* include/text.h: text_clip_right */

void text_draw_run(char *text, char *end, void *raster, int width, int mode, TextPen pen, float scale)
{
    char *p;

    switch (mode) {
    case 0:
        text_pen_x = pen.x;
        break;
    case 1:
        text_pen_x = pen.x - width;
        break;
    case 2:
        text_pen_x = pen.x - width / 2;
        break;
    case 3:
        text_pen_x = TEXT_CLIP_LEFT_READ;
        break;
    case 4:
        text_pen_x = TEXT_CLIP_LEFT_READ + (TEXT_CLIP_RIGHT_READ - TEXT_CLIP_LEFT_READ - width) / 2;
        break;
    case 5:
        text_pen_x = TEXT_CLIP_RIGHT_READ - width;
        break;
    }
    for (p = text; p < end; p++) {
        if (raster)
            text_draw_glyph(*p, raster);
        else
            text_layout_lines(*p, 1, scale);
    }
}
