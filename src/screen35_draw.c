/* screen35_draw 0x169290: byte for byte the original's (match_check.py: MATCH, 2026-11-13, adopted).
 * The continue screen: its message (when continue_message_id is set) at the top, the title in large letters, and
 * the two answers, the one the cursor is not on at alpha 64. */
#include "ui_draw.h"
#include "strings.h"

void screen35_draw(void)
{
    RwRGBA colour;

    font_current = 0;
    colour = *(RwRGBA *)continue_colour;
    text_set_clip(10, 10, 438, 630);
    colour.alpha = 255;
    if (continue_message_id != 0) {
        text_from_fb_x(0, 100);
        text_layout(string_lookup(continue_messages, continue_message_id), 0, 4, 1, 0, 1.0f);
    }
    colour.alpha = 255;
    text_set_colour((unsigned char *)&colour);
    text_from_fb_x(205, 150);
    text_layout(strings_res + 28118, 0, 0, 1, 0, 2.0f);
    colour.alpha = continue_cursor != 0 ? 255 : 64;
    text_set_colour((unsigned char *)&colour);
    text_from_fb_x(290, 210);
    text_layout(strings_res + 28115, 0, 0, 1, 0, 1.0f);
    colour.alpha = continue_cursor == 0 ? 255 : 64;
    text_set_colour((unsigned char *)&colour);
    text_from_fb_x(284, 190);
    text_layout(strings_res + 28111, 0, 0, 1, 0, 1.0f);
}
