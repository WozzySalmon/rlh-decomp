/* text_line_height 0x1b1028: the current font's line height plus 1. */
#include "text.h"

int text_line_height(void)
{
    return (font_table[font_current].line_height + 1) & 0xff;
}
