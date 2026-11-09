/* memcard_ascii_to_sjis 0x1597e8: UNCHECKED (match_check.py: NO MATCH, 21 words differ, ours 59 words, original 59; register allocation of the two classification variables (original: v1 and a0, ours v1 and a1) and the tail's temporaries).
 * Maps one ASCII character to its Shift-JIS full-width code, 0 when it has none (verified: disassembly). The
 * punctuation groups (0x20-0x2f, 0x3a-0x40, 0x5b-0x60, 0x7b-0x7e) are looked up in memcard_sjis_symbols by their
 * running index; digits, upper and lower case are a range base plus the offset in the group (memcard_sjis_ranges). */
#include "movie.h"

unsigned short memcard_ascii_to_sjis(unsigned char ch)
{
    int c;
    int offset;
    int kind;

    c = ch;
    offset = 0;
    if ((unsigned int)(c - 32) < 16) {
        kind = 0;
        offset = 1;
    }
    else if ((unsigned int)(c - 48) < 10)
        kind = 0;
    else if ((unsigned int)(c - 58) < 7)
        offset = 11;
    else if ((unsigned int)(c - 65) < 26)
        kind = 1;
    else if ((unsigned int)(c - 91) < 6)
        offset = 37;
    else if ((unsigned int)(c - 97) < 26)
        kind = 2;
    else if ((unsigned int)(c - 123) < 4)
        offset = 63;
    else
        return 0;
    if (offset) {
        int bias = offset + 31;

        return memcard_sjis_symbols[c - bias].sjis;
    }
    return memcard_sjis_ranges[kind].first + c - memcard_sjis_ranges[kind].ascii;
}
