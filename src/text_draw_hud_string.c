/* text_draw_hud_string 0x1b23f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08). */
/* text_draw_hud_string 0x1b23f0: draws a single-line aligned HUD string: selects font 1, sets the clip box
 * (10, 10, 438, 630), the colour (the default one at 0x410420 when `colour` is null) and the pen at (x, y), and draws
 * the text with text_draw_aligned in the given mode (inferred: function-notes; the calls and constants verified from
 * the words). */
#include "ui_draw.h"

OWN(0x410410, unsigned char font_current);

void text_draw_hud_string(char *text, int x, int y, unsigned char *colour, int a4)
{
    TextColour local;

    font_current = 1;
    text_set_clip(10, 10, 438, 630);
    if (colour == 0) {
        local = text_default_colour;
        text_set_colour((unsigned char *)&local);
    } else {
        text_set_colour(colour);
    }
    text_from_fb_x((short)x, (short)y);
    text_draw_aligned(text, 0, a4);
}
