/* text_draw_run 0x1b1c28: draws the characters of a run, or only lays them out when there is no raster,
 * glyph by glyph, from text up to end; first moves the pen's x by the mode (0 to the anchor, 1 ending at
 * it, 2 centred on it, 3 to the clip's left, 4 centred in the clip, 5 ending at the clip's right). */
#include "text.h"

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
        text_pen_x = text_clip_left;
        break;
    case 4:
        text_pen_x = text_clip_left + (text_clip_right - text_clip_left - width) / 2;
        break;
    case 5:
        text_pen_x = text_clip_right - width;
        break;
    }
    for (p = text; p < end; p++) {
        if (raster)
            text_draw_glyph(*p, raster);
        else
            text_layout_lines(*p, 1, scale);
    }
}
