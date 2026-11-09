/* text_draw_menu_string 0x1b2328: byte for byte the original's (match_check.py: MATCH, 2026-11-08). */
/* text_draw_menu_string 0x1b2328: draws a wrapped menu string: selects font 1, sets the clip box (10, 10, 438, 630),
 * the colour (the default one at 0x410420 when `colour` is null) and the pen at (x, y), and lays the text out in
 * mode 6 at scale 1.0 (inferred: function-notes; the calls and constants verified from the words). The prototype
 * (ui_draw.h) types the fourth parameter int; it is the colour pointer. */
#include "ui_draw.h"

OWN(0x410410, unsigned char font_current);

void text_draw_menu_string(const char *text, int x, int y, int a3)
{
    TextColour local;

    font_current = 1;
    text_set_clip(10, 10, 438, 630);
    if (a3 == 0) {
        local = text_default_colour;
        text_set_colour((unsigned char *)&local);
    } else {
        text_set_colour((unsigned char *)a3);
    }
    text_from_fb_x((short)x, (short)y);
    text_layout((char *)text, 0, 6, 1, 1.0f, 0);
}
