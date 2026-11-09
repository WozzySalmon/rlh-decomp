/* memcard_string_to_sjis 0x1598d8: UNCHECKED (match_check.py: NO MATCH, 9 words differ, ours 39 words, original 38; everything through the
 * loop is the original's, but the terminator's address is built in v1 and the return shifted from it (sra v0,v1) where the
 * original builds it in v0, stores there and shifts v0 in place in the jr's delay slot).
 * Converts a text string to Shift-JIS, one character at a time with memcard_ascii_to_sjis, storing each code with its
 * two bytes swapped (the memory card's order, inferred), then a zero terminator (verified: disassembly). The return
 * value (the terminator's address shifted right 16, which looks odd) is ignored by its one caller, card_icon_load. */
#include "movie.h"
#include "system.h"

int memcard_string_to_sjis(const char *text, unsigned short *out)
{
    int length;
    int i;
    register unsigned short *dst asm("$17");   /* pinned: unpinned, GCC gives i s1 and the store pointer s0, the reverse of the original */
    unsigned int code;
    unsigned int lo;

    i = 0;
    length = strlen(text);
    if (length > 0) {
        dst = out;
        do {
            code = memcard_ascii_to_sjis(text[i++]);
            lo = (code & 0xff) << 8;
            *dst++ = ((code >> 8) & 0xff) | lo;
        } while (i < length);
    }
    out[i] = 0;
    return (int)&out[i] >> 16;
}
