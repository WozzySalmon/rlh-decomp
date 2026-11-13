/* screen_rect_outline 0x1d0e78: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Draws a screen rectangle's outline as four lines through screen_line_draw: the
 * left edge first, then the bottom edge, then the right edge, then the top edge (the last a jump, not a call),
 * all with the same 4-byte colour record (verified from the words). */
#include "ui_draw.h"

void screen_rect_outline(int x0, int y0, int x1, int y1, const unsigned char *colour)
{
    screen_line_draw(x0, y0, x0, y1, colour);
    screen_line_draw(x0, y1, x1, y1, colour);
    screen_line_draw(x1, y0, x1, y1, colour);
    screen_line_draw(x0, y0, x1, y0, colour);
}
