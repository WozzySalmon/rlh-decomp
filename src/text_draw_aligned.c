/* text_draw_aligned 0x1b1d60: UNCHECKED (match_check.py: NO MATCH, 59 words differ, ours 115 words, original 115;
 * the original keeps the string in s1, the raster in s2 and the mode in s0, ours the string in s0 and the mode in
 * s1, and its case 3 stores the pen x in the jump's delay slot where ours shares the cases' stores).
 *
 * Draws one line of text: the advance per character is the font's line height - 5; the pen x is first moved by the mode (0 as it is, 1 ending at the
 * pen, 2 centred on it, 3 at the clip's left, 4 centred in the clip, 5 ending at the clip's right); then each character is drawn with
 * text_draw_glyph, or only laid out (text_layout_lines) when there is no raster, until the string ends or the pen passes the clip's right edge;
 * finally the pen y moves down by the line height. All verified from the words; the roles of the text_clip and text_pen words are inferred
 * from text_set_clip and text_from_fb_x. */

#include "text.h"
#include "card.h"

OWN(0x410408, Font *font_table);
OWN(0x410410, unsigned char font_current);

void text_draw_aligned(char *text, void *raster, int mode)
{
    int advance = font_table[font_current].line_height - 5;
    int width = advance * strlen(text);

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
        text_pen_x = text_clip_left;
        break;
    case 4:
        text_pen_x = text_clip_left + (text_clip_right - text_clip_left - width) / 2;
        break;
    case 5:
        text_pen_x = text_clip_right - width;
        break;
    }
    while (*text && text_pen_x < text_clip_right) {
        if (raster)
            text_draw_glyph(*text, raster);
        else
            text_layout_lines(*text, 1, 1.0f);
        text_pen_x += advance;
        text++;
    }
    text_pen_y += font_table[font_current].line_height;
}
