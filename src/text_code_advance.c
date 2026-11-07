/* text_code_advance 0x1b0ff0: the advance of one character in the current
 * font: its glyph's width plus 1, kept to a byte. */
#include "text.h"

int text_code_advance(char c)
{
    return (font_table[font_current].glyphs[c].width + 1) & 0xff;
}
