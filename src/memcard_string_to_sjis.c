/* memcard_string_to_sjis 0x1598d8: UNCHECKED (match_check.py: NO MATCH, 10 words differ, ours 38 words, original
 * 38; the index and the store pointer swap registers (ours s1 and s0, the original s0 and s1), which also moves
 * the first save and the index's zeroing; 2026-11-20: was a forced match, its register pin dropped by the owner's
 * rule of 2026-11-19). The forced match's notes: it is declared void; found by decomp-permuter.
 * Converts a text string to Shift-JIS, one character at a time with memcard_ascii_to_sjis, storing each code with its
 * two bytes swapped (the memory card's order, inferred), then a zero terminator (verified: disassembly). The return
 * value (the terminator's address shifted right 16, which looks odd) is ignored by its one caller, card_icon_load. */
#include "movie.h"
#include "system.h"

/* Declared void, and its last statement still returns a value: this compiler warns and builds the value in v0
 * all the same, which is the original's code (the address in v0, shifted in the jr's delay slot). Declared int,
 * the value goes through another register (decomp-permuter, 2026-11-10). */
void memcard_string_to_sjis(const char *text, unsigned short *out)
{
    int length;
    int i;
    unsigned short *dst;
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
