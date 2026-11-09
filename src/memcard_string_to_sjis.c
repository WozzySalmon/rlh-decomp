/* memcard_string_to_sjis 0x1598d8: UNCHECKED (match_check.py: NO MATCH, 23 words differ, ours 39 words, original 38; register allocation (i and the store pointer swap s0/s1) and where the returned shift is scheduled).
 * Converts a text string to Shift-JIS, one character at a time with memcard_ascii_to_sjis, storing each code with its
 * two bytes swapped (the memory card's order, inferred), then a zero terminator (verified: disassembly). The return
 * value (the terminator's address shifted right 16, which looks odd) is ignored by its one caller, card_icon_load. */
#include "movie.h"
#include "system.h"

int memcard_string_to_sjis(const char *text, unsigned short *out)
{
    int length;
    int i;
    unsigned int code;
    unsigned short *end;

    i = 0;
    length = strlen(text);
    if (length > 0) {
        do {
            code = memcard_ascii_to_sjis(text[i]);
            out[i] = ((code >> 8) & 0xff) | ((code & 0xff) << 8);
            i++;
        } while (i < length);
    }
    end = out + i;
    *end = 0;
    return (int)end >> 16;
}
