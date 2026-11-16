/* text_code_advance 0x1b0ff0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the file's
 * own gp-relative OWN globals, the font found as an integer sum offset + (unsigned)font_table, and the width's low
 * byte read as one lbu).
 * The advance of one character in the current
 * font: its glyph's width plus 1, kept to a byte (verified: the low byte of the
 * width is read with one lbu at +0x2c, the font's glyph array is at +0x1c and
 * the width at +0x10 in a glyph). The font is found as an integer sum
 * (offset + (unsigned)font_table): written as pointer arithmetic, GCC puts the
 * table first in the addu, the original puts the offset first. */
#include "text.h"

OWN(0x410408, Font *font_table);
OWN(0x410410, unsigned char font_current);

int text_code_advance(char c)
{
    int offset = font_current * sizeof(Font);
    Font *font = (Font *)(offset + (unsigned)font_table);
    unsigned char *glyph = (unsigned char *)font + c * sizeof(Glyph);
    return (glyph[0x1c + 0x10] + 1) & 0xff;
}
