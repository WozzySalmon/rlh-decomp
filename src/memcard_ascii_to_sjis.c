/* memcard_ascii_to_sjis 0x1597e8: UNCHECKED (match_check.py: NO MATCH, 21 words differ, ours 59 words, original
 * 59; was a forced match until 2026-11-20). Maps one ASCII character to its Shift-JIS full-width code, 0 when it
 * has none (verified: disassembly). The punctuation groups (0x20-0x2f, 0x3a-0x40, 0x5b-0x60, 0x7b-0x7e) are
 * looked up in memcard_sjis_symbols by their running index; digits, upper and lower case are a range base plus
 * the offset in the group (memcard_sjis_ranges).
 * `kind` has no start value: every path that reaches the range table assigns it first, and that is what keeps the
 * group assignments as real stores, giving the original's branch layout (pass 2, batch 171: an initial value made
 * the digits group's store disappear and inverted its branch). It is held in a one-field struct so cc1, which does
 * not connect the offset tests to the later branch, does not report a false uninitialised warning. The symbol
 * index's `bias` is a local, as in the original's source; no register pins or asms are used.
 * memcard_sjis_ranges is at 0x2dda98, the original's `lui v1,0x2e` / `addiu v1,v1,-9576`, where the three {first,
 * ascii} records sit in the file (verified: the ELF's bytes); the header said 0x2db4a8 (zeros) until pass 2, batch 038. */
#include "movie.h"

unsigned short memcard_ascii_to_sjis(unsigned char ch)
{
    int c;
    int offset = 0;
    struct { int k; } kind;

    c = ch;
    if ((unsigned int)(c - 32) < 16) {
        kind.k = 0;
        offset = 1;
    }
    else if ((unsigned int)(c - 48) < 10)
        kind.k = 0;
    else if ((unsigned int)(c - 58) < 7)
        offset = 11;
    else if ((unsigned int)(c - 65) < 26)
        kind.k = 1;
    else if ((unsigned int)(c - 91) < 6)
        offset = 37;
    else if ((unsigned int)(c - 97) < 26)
        kind.k = 2;
    else if ((unsigned int)(c - 123) < 4)
        offset = 63;
    else
        return 0;
    if (offset) {
        int bias;

        SjisSymbol *p;

        bias = offset + 31;
        p = &memcard_sjis_symbols[c - bias];
        return p->sjis;
    }
    return memcard_sjis_ranges[kind.k].first + c - memcard_sjis_ranges[kind.k].ascii;
}
