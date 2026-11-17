/* text_layout_lines 0x1b1668: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the font is
 * built as offset + font_table, glyph_codes is indexed by a plain int, and the clip record's edges are read
 * through text_clip_saved, r1644).
 * Lays out and draws one character of a text run at the pen. It maps the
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
    int offset;
    int x, y, x2, y2;
    float u0, v0, u1, v1;
    /* nudge: the original keeps the clip distance in $f0, the division's denominator in $f1 and the
     * texture span in $f2 in each of the four clip blocks (no call between each set and use). */
    register float dd asm("$f0");
    register float dy asm("$f1");
    register float sp asm("$f2");
    /* nudge: the original fixes the character and the advance flag in these registers. */
    int ch;
    register int adv asm("$7");
    register signed char digit asm("$2");

    adv = advance;
    ch = c;
    if (ch == ' ') {
        if (adv)
            text_pen_x = (unsigned short)text_pen_x + 8;
        return;
    }
    if (ch == '\\') {
        text_held_pending = 1;
        return;
    }
    if (text_held_pending) {
        if (ch == '_') {
            text_held_pending = 0;
            text_held_scheme = 1;
            return;
        }
        text_held_pending = 0;
        digit = (char)(ch - '0');
        ch = (char)digit;
    }
    if (text_held_scheme) {
        text_held_scheme = 0;
        digit = (char)(ch - '0');
        ch = (char)pad_glyph_rows[control_scheme][(int)digit].glyph;
    }
    code = ch;
    if (code < 8 || code == 10)
        text_held_active = 1;
    code = glyph_codes[ch];
    offset = font_current * sizeof(Font);
    font = (Font *)(offset + (unsigned)font_table);
    u0 = font->glyphs[code].u0;
    v0 = font->glyphs[code].v0;
    u1 = font->glyphs[code].u1;
    v1 = font->glyphs[code].v1;
    y = text_pen_y;
    x = text_pen_x;
    y2 = y + (short)(font->glyphs[code].height * scale);
    x2 = x + (short)(font->glyphs[code].width * scale);
    if (adv) {
        if ((unsigned)(code - 136) < 8)
            text_pen_x = (unsigned short)text_pen_x + (int)(scale * 5.0f + 8.0f);
        else
            text_pen_x = (unsigned short)text_pen_x + (int)(text_code_advance(code) * scale);
    }
    if (y < text_clip_saved_top) {
        dd = (float)(short)(text_clip_saved_top - y);
        dy = (float)(y2 - y);
        sp = (v1 - v0) / dy;
        v0 += dd * sp;
    }
    if (x < (&text_clip_saved)->left) {
        dd = (float)(short)((&text_clip_saved)->left - x);
        dy = (float)(x2 - x);
        sp = (u1 - u0) / dy;
        u0 += dd * sp;
    }
    if ((&text_clip_saved)->bottom < y2) {
        dd = (float)(short)(y2 - (&text_clip_saved)->bottom);
        dy = (float)(y2 - y);
        sp = (v1 - v0) / dy;
        v1 -= dd * sp;
    }
    if ((&text_clip_saved)->right < x2) {
        dd = (float)(short)(x2 - (&text_clip_saved)->right);
        dy = (float)(x2 - x);
        sp = (u1 - u0) / dy;
        u1 -= dd * sp;
    }
    if (y <= text_clip_saved_top)
        y = text_clip_saved_top;
    if (y2 >= (&text_clip_saved)->bottom)
        y2 = (&text_clip_saved)->bottom;
    if (x <= (&text_clip_saved)->left)
        x = (&text_clip_saved)->left;
    if (x2 >= (&text_clip_saved)->right)
        x2 = (&text_clip_saved)->right;
    if (y < y2 && x < x2) {
        if (text_held_active) {
            TextColour colour;
            /* nudge: keep the colour's %hi before the conversion. */
            register TextColour *held asm("$2");
            held = &text_layout_held_colour;
            asm volatile("" ::: "memory");
            colour = *held;
            text_held_active = 0;
            screen_rect_draw(text_font_texture((char)code), x, y, x2, y2, u0, v0, u1, v1, &colour);
        } else {
            screen_rect_draw(text_font_texture((char)code), x, y, x2, y2, u0, v0, u1, v1, &text_current_colour);
        }
    }
}
