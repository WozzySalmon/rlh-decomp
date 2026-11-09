/* gs_push_alpha_1 0x159770: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 28 words, original 28; register choice of the two pcpyld results and where the second constant load goes).
 * Pushes two 128-bit words on the GIF packet at dma_cursor after making room for them: a GIF tag (NLOOP 1, EOP, one
 * register, the A+D register descriptor 0xe) and the A+D write of `alpha` to the GS register ALPHA_1 (0x42)
 * (verified: disassembly; the register names inferred from the GS manual). The 128-bit words are built with pcpyld,
 * which GCC has no operator for: a small macro does it (as RenderWare's own headers do, inferred). */
#include "movie.h"
#include "shadow.h"

typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))

void gs_push_alpha_1(unsigned long alpha)
{
    u128 word;

    rwsky_dma_ensure_packet_space(1, -2);
    MAKE128(word, 14UL, 0x1000000000008001UL);
    *((u128 *)dma_cursor)++ = word;
    MAKE128(word, 0x42UL, alpha);
    *((u128 *)dma_cursor)++ = word;
}
