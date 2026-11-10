/* screen_tint_hold_draw 0x16edd0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Unless the tint is fading (fade_active is 1), draws it whole: its alpha is the maximum's low byte
 * (verified from the disassembly). */
#include "ui_draw.h"

void screen_tint_hold_draw(void)
{
    if (fade_active() == 1)
        return;
    screen_tint.alpha = (unsigned char)screen_tint.alpha_max;
    screen_rect_draw(-1, 0, 0, 640, 448, &screen_tint, 0.0f, 0.0f, 1.0f, 1.0f);
}
