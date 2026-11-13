/* screen_rect_fill_lines 0x1d0d98: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Fills a screen rectangle with parallel lines: rows y0 to y1 drawn as
 * horizontal lines when the rectangle is at least as wide as it is tall, columns x0 to x1 drawn as vertical
 * lines otherwise. Each line goes through screen_line_draw with the same 4-byte colour record (verified from
 * the words: x1 - x0 is compared with y1 - y0, then the loop runs to the far edge inclusive). */
#include "ui_draw.h"

void screen_rect_fill_lines(int x0, int y0, int x1, int y1, const unsigned char *colour)
{
    int i;

    if (x1 - x0 >= y1 - y0) {
        for (i = y0; i <= y1; i++)
            screen_line_draw(x0, i, x1, i, colour);
    } else {
        for (i = x0; i <= x1; i++)
            screen_line_draw(i, y0, i, y1, colour);
    }
}
