/* gs_push_alpha_1 0x159770: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 28 words, original 28; GCC
 * hoists the second word's constant 0x42 into the first word's load delay slot, the original loads it after the
 * first store (two word variables, or the halves set in the other order, are further off); 2026-11-20: was a forced
 * match, its identity asm between the two words dropped by the owner's rule of 2026-11-19).
 * Pushes two 128-bit words on the GIF packet at dma_cursor after making room for them: a GIF tag (NLOOP 1, EOP, one
 * register, the A+D register descriptor 0xe) and the A+D write of `alpha` to the GS register ALPHA_1 (0x42)
 * (verified: disassembly; the register names inferred from the GS manual). The 128-bit words are built with pcpyld,
 * which GCC has no operator for: the halves are kept in `hi` and `lo` and a small macro joins them (as RenderWare's
 * own headers do, inferred). */
#include "movie.h"
#include "shadow.h"

typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))

void gs_push_alpha_1(unsigned long alpha)
{
    u128 word;
    unsigned long hi;
    unsigned long long lo;

    rwsky_dma_ensure_packet_space(1, -2);
    lo = 0x1000000000008001UL;
    hi = 14UL;
    MAKE128(word, hi, lo);
    *((u128 *)dma_cursor)++ = word;
    lo = alpha;
    hi = 0x42UL;
    MAKE128(word, hi, lo);
    *((u128 *)dma_cursor)++ = word;
}
