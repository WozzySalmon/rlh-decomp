/* memcard_ascii_to_sjis 0x1597e8: UNCHECKED (match_check.py: NO MATCH, 49 words differ, ours 57 words, original
 * 59; the kind's zero and its branch are laid out differently (the original zeroes it in a branch delay slot), and
 * the bias and the table address swap registers; 2026-11-20: was a forced match, its two register pins and empty
 * asm dropped by the owner's rule of 2026-11-19). The forced match's notes: the table address is in a local with
 * an empty asm after it, which keeps the post-reload scheduler from hoisting c - bias above the table's lui.
 * Maps one ASCII character to its Shift-JIS full-width code, 0 when it has none (verified: disassembly). The
 * punctuation groups (0x20-0x2f, 0x3a-0x40, 0x5b-0x60, 0x7b-0x7e) are looked up in memcard_sjis_symbols by their
 * running index; digits, upper and lower case are a range base plus the offset in the group (memcard_sjis_ranges).
 * `kind` and the symbol index's `bias` are held in the original's registers (a0 and v0) by pinning them, which
 * writes no instruction: no source shape reached those two registers. `offset` and `kind` are initialised in their
 * declarations (not by assignments later): that is what keeps `offset = 0` at the top of the function and puts the
 * first group's `kind = 0` in its branch's delay slot, as the original has them (pass 2, batch 121: 6 words were
 * left with the assignments, and this took them). The first group's `kind = 0` is then dead but harmless.
 * memcard_sjis_ranges is at 0x2dda98, the original's `lui v1,0x2e` / `addiu v1,v1,-9576`, where the three {first,
 * ascii} records sit in the file (verified: the ELF's bytes); the header said 0x2db4a8 (zeros) until pass 2, batch 038. */
#include "movie.h"

unsigned short memcard_ascii_to_sjis(unsigned char ch)
{
    int c;
    int offset = 0;
    int kind = 0;

    c = ch;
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
        int bias;

        SjisSymbol *p;

        bias = offset + 31;
        /* The address in a local with an empty asm after it: the post-reload scheduler otherwise hoists
         * `c - bias` above the table's lui (the same instructions in the original's order); the asm writes
         * no instruction (batch 161: 2 words to 0). */
        p = &memcard_sjis_symbols[c - bias];
        return p->sjis;
    }
    return memcard_sjis_ranges[kind].first + c - memcard_sjis_ranges[kind].ascii;
}
