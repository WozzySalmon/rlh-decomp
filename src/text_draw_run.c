/* text_draw_run 0x1b1c28: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the clip's edges
 * are read through the text_clip record, as text_align_width does).
 * Draws the characters of a run, or only lays them out when there is no raster,
 * glyph by glyph, from text up to end; first moves the pen's x by the mode (0 to the anchor, 1 ending at
 * it, 2 centred on it, 3 to the clip's left, 4 centred in the clip, 5 ending at the clip's right).
 * The original builds the clip edges' address (lui, then the load), as a read through the text_clip record does;
 * text_clip_left and text_clip_right alone compile gp-relative (verified by the match). */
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
        text_pen_x = text_clip.left;
        break;
    case 4:
        text_pen_x = text_clip.left + (text_clip.right - text_clip.left - width) / 2;
        break;
    case 5:
        text_pen_x = text_clip.right - width;
        break;
    }
    for (p = text; p < end; p++) {
        if (raster)
            text_draw_glyph(*p, raster);
        else
            text_layout_lines(*p, 1, scale);
    }
}
