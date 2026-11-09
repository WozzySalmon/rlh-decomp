/* memcard_ascii_to_sjis 0x1597e8: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 59 words, original 59; the original keeps `offset = 0` right after the character's mask and puts the first group's `kind = 0` in the branch's delay slot where ours defers `offset = 0` into it, and it schedules the symbol table's `lui` before `subu c - bias` where ours does that after: both are the scheduler, the instructions are the same).
 * Maps one ASCII character to its Shift-JIS full-width code, 0 when it has none (verified: disassembly). The
 * punctuation groups (0x20-0x2f, 0x3a-0x40, 0x5b-0x60, 0x7b-0x7e) are looked up in memcard_sjis_symbols by their
 * running index; digits, upper and lower case are a range base plus the offset in the group (memcard_sjis_ranges).
 * `kind` and the symbol index's `bias` are held in the original's registers (a0 and v0) by pinning them, which
 * writes no instruction: no source shape reached those two registers.
 * The header's memcard_sjis_ranges address is not the one the original reads: its `addiu v1,v1,-9576` with
 * `lui v1,0x2e` is 0x2dda98, where the three {first, ascii} records sit in the file (verified: the ELF's bytes),
 * not 0x2db4a8 (zeros); a header change is proposed in the batch's results. */
#include "movie.h"

unsigned short memcard_ascii_to_sjis(unsigned char ch)
{
    int c;
    int offset;
    register int kind asm("$4");     /* the original's a0 */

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
        register int bias asm("$2");     /* the original's v0 */

        bias = offset + 31;
        return memcard_sjis_symbols[c - bias].sjis;
    }
    return memcard_sjis_ranges[kind].first + c - memcard_sjis_ranges[kind].ascii;
}
