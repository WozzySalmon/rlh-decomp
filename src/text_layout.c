/* text_layout 0x1b2078: byte for byte the original's (match_check.py: MATCH, 2026-12-25, since the pen is one record,
 * text_pen, and its by-value copies are block-local records assigned inside the call's argument (slot at 32(sp) after
 * width)).
 * Lays out a string and draws it through text_draw_run.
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

OWN(0x4103f8, TextClipState text_clip);         /* text.h names it */
OWN(0x410408, Font *font_table);            /* text.h names it */
OWN(0x410410, unsigned char font_current);  /* text.h names it */

char *text_layout(char *text, int a1, int mode, int a3, void *raster, float scale)
{
    unsigned short width;
    char *next;
    TextPos pen;

    width = 0;
    if (a1 != 0) {
        text_pen.x = text_clip.left;
        text_pen.y = text_clip.top;
    }
    pen = text_pen;
    if (a3 == 0) {
        next = text + strlen(text);
        text_layout_measure(text, (unsigned short)(font_table[font_current].line_height * strlen(text)),
                            &width, 1.0f);
        {
            TextPen arg;
            text_draw_run(text, next, raster, width, mode, arg = *(TextPen *)&pen, scale);
        }
        return next + 1;
    }
    while (*text != 0) {
        /* The blocks with `arg` are the compiler's by-value copies of the pen (the original's 4-byte temporary at
         * 32(sp), after width at 16(sp)): a block-local record assigned inside the argument, so the copy is made
         * as the argument is set up and the slot comes after width's (verified against the words). */
        {
            TextPos arg;
            next = text_layout_measure(text, (unsigned short)text_align_width(arg = pen, mode), &width, 1.0f);
        }
        {
            TextPen arg;
            text_draw_run(text, next, raster, width, mode, arg = *(TextPen *)&pen, scale);
        }
        text_pen.x = text_clip.left;
        {
            int y = (unsigned short)text_pen.y + (int)((float)(font_table[font_current].line_height + 1) * scale);

            text_pen.y = y;
            text = next;
            if (text_clip.bottom < (short)y)
                return text;
        }
    }
    return text;
}
