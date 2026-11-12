/* screen_tint_draw 0x16ed00: byte for byte the original's (match_check.py: MATCH, 2026-11-12, adopted).
 * Draws the screen tint as a full-screen rectangle (0,0 to 640,448, no texture) in the tint record's
 * colour, its alpha the maximum scaled by how much of the fade is left (or what is left of the maximum, when the tint is held), then
 * counts the fade down by one (verified from the disassembly). */
#include "ui_draw.h"

void screen_tint_draw(int unused)
{
    int alpha;

    alpha = (int)((float)screen_tint.alpha_max * (1.0f - (float)screen_tint.frames_left / (float)screen_tint.frames));
    if (screen_tint.hold)
        alpha = screen_tint.alpha_max - alpha;
    if (screen_tint.alpha_max < alpha)
        alpha = screen_tint.alpha_max;
    screen_tint.alpha = alpha;
    screen_rect_draw(-1, 0, 0, 640, 448, 0.0f, 0.0f, 1.0f, 1.0f, &screen_tint);
    if (screen_tint.frames_left) {
        int left = (int)screen_tint.frames_left - 1;

        screen_tint.frames_left = left >= 0 ? left : 0;
    }
}
