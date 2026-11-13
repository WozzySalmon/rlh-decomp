/* text_layout 0x1b2078: lays out a string and draws it through text_draw_run.
 *
 * With a3 == 0 the whole string is one run: the limit is the font's line height times its length, so nothing wraps,
 * and the next string is returned as one past the terminator. Otherwise each line is measured against the width the
 * alignment mode leaves (text_align_width), drawn, and the pen drops (line height + 1) x scale to the clip's left
 * edge; it stops once the pen is past the clip's bottom, or the text ends, and returns where it stopped.
 *
 * a1 != 0 first puts the pen at the clip's top left. Verified from the words; the roles of a1 and a3 are inferred
 * from their use (a1 resets the pen, a3 = 0 asks for the single unwrapped run). The pen is copied as one 4-byte
 * object, so the original has it as one TextPos record (verified: the copy's lwl/lwr). */
#include "text.h"
#include "system.h"

OWN(0x4103f8, short text_clip_top);         /* text.h names it */
OWN(0x410408, Font *font_table);            /* text.h names it */
OWN(0x410410, unsigned char font_current);  /* text.h names it */
OWN(0x410438, short text_pen_x);            /* text.h names it */
OWN(0x41043a, short text_pen_y);            /* text.h names it */

char *text_layout(char *text, int a1, int mode, int a3, void *raster, float scale)
{
    unsigned short width;
    char *next;
    TextPos pen;

    width = 0;
    if (a1 != 0) {
        text_pen_x = text_clip_left;
        text_pen_y = text_clip_top;
    }
    pen = *(TextPos *)&text_pen_x;
    if (a3 == 0) {
        next = text + strlen(text);
        text_layout_measure(text, (unsigned short)(font_table[font_current].line_height * strlen(text)),
                            &width, 1.0f);
        text_draw_run(text, next, raster, width, mode, *(TextPen *)&pen, scale);
        return next + 1;
    }
    while (*text != 0) {
        next = text_layout_measure(text, (unsigned short)text_align_width(pen, mode), &width, 1.0f);
        text_draw_run(text, next, raster, width, mode, *(TextPen *)&pen, scale);
        text_pen_x = text_clip_left;
        text_pen_y = text_pen_y + (int)((float)(font_table[font_current].line_height + 1) * scale);
        text = next;
        if (text_clip_bottom < text_pen_y)
            return text;
    }
    return text;
}
