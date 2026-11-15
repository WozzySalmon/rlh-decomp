/* text_line_height 0x1b1028: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the font's
   address is built as offset + table and line_height's low byte is read). The current font's line height plus 1. */
#include "text.h"

OWN(0x410408, Font *font_table);
OWN(0x410410, unsigned char font_current);

int text_line_height(void)
{
    int offset = font_current * sizeof(Font);
    Font *font = (Font *)(offset + (unsigned)font_table);
    return (((unsigned char *)font)[0x10] + 1) & 0xff;   /* line_height's low byte: the original's lbu (verified) */
}
