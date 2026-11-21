/* text_draw_aligned 0x1b1d60: byte for byte the original's (match_check.py: MATCH, 2026-11-20, since the switch
 * writes the pen through its record view and case 3 reads the clip record, keeping the switch blocks and the
 * loop's plain reload).
 *
 * Draws one line of text: the advance per character is the font's line height - 5; the pen x is first moved by the mode (0 as it is, 1 ending at the
 * pen, 2 centred on it, 3 at the clip's left, 4 centred in the clip, 5 ending at the clip's right); then each character is drawn with
 * text_draw_glyph, or only laid out (text_layout_lines) when there is no raster, until the string ends or the pen passes the clip's right edge;
 * finally the pen y moves down by the line height. All verified from the words; the roles of the text_clip and text_pen words are inferred
 * from text_set_clip and text_from_fb_x.
 *
 * The pen is read once, at the loop's entry, and carried in a register (`lh s0,...` then `addu s0,s0,s3` per pass, verified): a callee's
 * change to text_pen_x never reaches the pen the loop adds to or stores. The loop's test reads text_pen_x again into its own local, so the
 * test's sign extension of the pen comes out in a register of its own (v0) instead of being written back over the carried pen (s0).
 * The switch's stores are written through a TextPen view of text_pen_x. That view has a different alias set from the loop's plain short read,
 * so GCC keeps the read as the original's single `lh s0,-27448(gp)` instead of folding a switch arm's stored value into it (verified by the
 * instruction compare). Case 3 reads the left edge through the clip record, which keeps that arm's load and store in a block of their own;
 * the store then stays in its branch's delay slot instead of being cross-jumped into the case 1/5 shared tail (verified the same way).
 * The values read and written are the same through either view; no byte of the pen or clip changes meaning. */

#include "text.h"
#include "card.h"

OWN(0x410408, Font *font_table);
OWN(0x410410, unsigned char font_current);

void text_draw_aligned(char *text, void *raster, int mode)
{
    int advance = font_table[font_current].line_height - 5;
    int width = advance * strlen(text);
    int pen;
    int tested;

    switch (mode) {
    case 0:
        break;
    case 1:
        ((TextPen *)&text_pen_x)->x = (unsigned short)(text_pen_x - width);
        break;
    case 2:
        ((TextPen *)&text_pen_x)->x = (unsigned short)(text_pen_x - width / 2);
        break;
    case 3:
        ((TextPen *)&text_pen_x)->x = (unsigned short)((TextClipState *)&text_clip)->left;
        break;
    case 4:
        ((TextPen *)&text_pen_x)->x = (unsigned short)(text_clip_left + (text_clip_right - text_clip_left - width) / 2);
        break;
    case 5:
        ((TextPen *)&text_pen_x)->x = (unsigned short)(text_clip_right - width);
        break;
    }
    pen = text_pen_x;
    while (*text && (tested = text_pen_x) < text_clip_right) {
        if (raster)
            text_draw_glyph(*text, raster);
        else
            text_layout_lines(*text, 1, 1.0f);
        pen += advance;
        text_pen_x = pen;
        text++;
    }
    text_pen_y += font_table[font_current].line_height;
}
