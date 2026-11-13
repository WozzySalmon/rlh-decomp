/* text_layout_lines 0x1b1668: lays out and draws one character of a text run at the pen. It maps the
 * character to a glyph in the current font (a '\\' starts a two-character pad-code sequence; the digit of
 * a '\\_N' form comes from the control scheme's table), scales the glyph's size by the scale, takes its
 * texture rectangle, and draws the quad at the pen with screen_rect_draw: the texture rectangle is first
 * clipped against the clip rectangle text_set_clip keeps (its four edges are moved in by the part of the
 * quad outside), then the quad's geometry is clamped to the clip (top and left to the maximum, bottom and
 * right to the minimum) and the quad is only drawn when what is left has a width and a height. A glyph
 * after a pad code is drawn with the held colour instead of the plain one (and clears it). The pen then
 * advances by the glyph's advance scaled, or by scale * 5 + 8 for the icon glyphs 136 to 143, unless
 * advance is 0. A space only moves the pen by 8, and a '\\' only arms the pad-code sequence. */
#include "text.h"
#include "pad_input.h"
#include "ui_draw.h"

OWN(0x410424, int text_held_pending);
OWN(0x410428, int text_held_scheme);
OWN(0x41042c, int text_held_active);
OWN(0x410408, Font *font_table);
OWN(0x410410, unsigned char font_current);
OWN(0x410400, short text_clip_saved_top);
OWN(0x410418, TextColour text_current_colour);

void text_layout_lines(char c, int advance, float scale)
{
    Font *font;
    int code;
    int w, h;
    int x, y, x2, y2;
    float u0, v0, u1, v1;

    if (c == ' ') {
        if (advance)
            text_pen_x = (unsigned short)text_pen_x + 8;
        return;
    }
    if (c == '\\') {
        text_held_pending = 1;
        return;
    }
    if (text_held_pending) {
        if (c == '_') {
            text_held_pending = 0;
            text_held_scheme = 1;
            return;
        }
        text_held_pending = 0;
        c = c - '0';
    }
    if (text_held_scheme) {
        text_held_scheme = 0;
        c = pad_glyph_rows[control_scheme][(char)(c - '0')].glyph;
    }
    code = c;
    if (code < 8 || code == 10)
        text_held_active = 1;
    font = &font_table[font_current];
    code = glyph_codes[code];
    w = (short)(font->glyphs[code].width * scale);
    h = (short)(font->glyphs[code].height * scale);
    u0 = font->glyphs[code].u0;
    v0 = font->glyphs[code].v0;
    u1 = font->glyphs[code].u1;
    v1 = font->glyphs[code].v1;
    x = text_pen_x;
    y = text_pen_y;
    x2 = x + w;
    y2 = y + h;
    if (advance) {
        if ((unsigned)(code - 136) < 8)
            text_pen_x = (unsigned short)text_pen_x + (int)(scale * 5.0f + 8.0f);
        else
            text_pen_x = (unsigned short)text_pen_x + (int)(text_code_advance(code) * scale);
    }
    if (y < text_clip_saved_top)
        v0 += (float)(short)(text_clip_saved_top - y) * ((v1 - v0) / (float)(y2 - y));
    if (x < text_clip_saved_left)
        u0 += (float)(short)(text_clip_saved_left - x) * ((u1 - u0) / (float)(x2 - x));
    if (text_clip_saved_bottom < y2)
        v1 -= (float)(short)(y2 - text_clip_saved_bottom) * ((v1 - v0) / (float)(y2 - y));
    if (text_clip_saved_right < x2)
        u1 -= (float)(short)(x2 - text_clip_saved_right) * ((u1 - u0) / (float)(x2 - x));
    if (y <= text_clip_saved_top)
        y = text_clip_saved_top;
    if (y2 >= text_clip_saved_bottom)
        y2 = text_clip_saved_bottom;
    if (x <= text_clip_saved_left)
        x = text_clip_saved_left;
    if (x2 >= text_clip_saved_right)
        x2 = text_clip_saved_right;
    if (y < y2 && x < x2) {
        if (text_held_active) {
            TextColour colour = text_layout_held_colour;
            text_held_active = 0;
            screen_rect_draw(text_font_texture((char)code), x, y, x2, y2, u0, v0, u1, v1, &colour);
        } else {
            screen_rect_draw(text_font_texture((char)code), x, y, x2, y2, u0, v0, u1, v1, &text_current_colour);
        }
    }
}
