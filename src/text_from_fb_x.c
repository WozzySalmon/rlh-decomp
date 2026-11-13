/* text_from_fb_x 0x1b10b0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Puts the text pen at a framebuffer position: x in
 * the text space (0.8 of the framebuffer's, truncated toward zero) and y as
 * it is. */
#include "text.h"

void text_from_fb_x(int x, int y)
{
    text_pen_y = y;
    text_pen_x = (short)((float)(short)x * 0.8f);
}
