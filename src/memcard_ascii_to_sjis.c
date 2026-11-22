/* memcard_ascii_to_sjis 0x1597e8: byte for byte the original's (match_check.py: MATCH, 2026-11-21, res local
 * initialised to 0 keeps offset, kind and bias in the original registers and preserves the digits kind store).
 * Maps one ASCII character to its Shift-JIS full-width code, 0 when it
 * has none (verified: disassembly). The punctuation groups (0x20-0x2f, 0x3a-0x40, 0x5b-0x60, 0x7b-0x7e) are
 * looked up in memcard_sjis_symbols by their running index; digits, upper and lower case are a range base plus
 * the offset in the group (memcard_sjis_ranges).
 * Holding the result in `unsigned short res = 0;` lets GCC keep `offset`, `kind` and `bias` in the original's
 * registers (v1, a0, v0) and preserve the digits branch's `kind = 0` store in plain C.
 * memcard_sjis_ranges is at 0x2dda98, the original's `lui v1,0x2e` / `addiu v1,v1,-9576`, where the three {first,
 * ascii} records sit in the file (verified: the ELF's bytes); the header said 0x2db4a8 (zeros) until pass 2, batch 038. */
#include "movie.h"

unsigned short memcard_ascii_to_sjis(unsigned char ch)
{
    int c = ch;
    int offset = 0;
    int kind = 0;
    unsigned short res = 0;

    if (c >= 32 && c <= 47)
        offset = 1;
    else if (c >= 48 && c <= 57)
        kind = 0;
    else if (c >= 58 && c <= 64)
        offset = 11;
    else if (c >= 65 && c <= 90)
        kind = 1;
    else if (c >= 91 && c <= 96)
        offset = 37;
    else if (c >= 97 && c <= 122)
        kind = 2;
    else if (c >= 123 && c <= 126)
        offset = 63;
    else
        return res;
    if (offset) {
        int bias = offset + 31;
        res = memcard_sjis_symbols[c - bias].sjis;
    } else {
        res = memcard_sjis_ranges[kind].first + c - memcard_sjis_ranges[kind].ascii;
    }
    return res;
}
