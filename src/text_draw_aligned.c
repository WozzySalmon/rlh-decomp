/* text_draw_aligned 0x1b1d60: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 115 words, original 115; the loop's rotated test sign-extends the pen into s0 where the original uses v0, so the clip's right edge takes v0 instead of v1).
 *
 * Draws one line of text: the advance per character is the font's line height - 5; the pen x is first moved by the mode (0 as it is, 1 ending at the
 * pen, 2 centred on it, 3 at the clip's left, 4 centred in the clip, 5 ending at the clip's right); then each character is drawn with
 * text_draw_glyph, or only laid out (text_layout_lines) when there is no raster, until the string ends or the pen passes the clip's right edge;
 * finally the pen y moves down by the line height. All verified from the words; the roles of the text_clip and text_pen words are inferred
 * from text_set_clip and text_from_fb_x.
 *
 * The pen is read once per character and the advance added to that value, not to text_pen_x after the drawing call: the original loads
 * it at the loop's test into s0 (verified: `lh s0,...` then `addu s0,s0,s3` per pass), so whatever a callee does to text_pen_x is
 * overwritten. Hence the `pen` local, assigned in the loop's condition.
 * case 3's read of text_clip_left is a volatile view, a compiler nudge: the original keeps that arm's load and store in a block of their
 * own (the store in its branch's delay slot, so the assembler writes it gp-relative), while a plain read lets the compiler cross-jump the
 * arm's store into the case 1/5 shared `text_pen_x = X - width` tail (the store then is the absolute `lui at; sh` pair and the whole
 * switch is 8 bytes short); with the volatile read every word of the switch matches. The value read is the same either way. */

#include "text.h"
#include "card.h"

OWN(0x410408, Font *font_table);
OWN(0x410410, unsigned char font_current);

void text_draw_aligned(char *text, void *raster, int mode)
{
    int advance = font_table[font_current].line_height - 5;
    int width = advance * strlen(text);
    int pen;

    switch (mode) {
    case 0:
        break;
    case 1:
        text_pen_x = text_pen_x - width;
        break;
    case 2:
        text_pen_x = text_pen_x - width / 2;
        break;
    case 3:
        text_pen_x = *(volatile short *)&text_clip_left;
        break;
    case 4:
        text_pen_x = text_clip_left + (text_clip_right - text_clip_left - width) / 2;
        break;
    case 5:
        text_pen_x = text_clip_right - width;
        break;
    }
    while (*text && (pen = text_pen_x) < text_clip_right) {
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
