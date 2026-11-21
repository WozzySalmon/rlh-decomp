/* gs_push_alpha_1 0x159770: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since each word is
 * pushed by a do { } while (0) packet macro like particle_upload's ADDTOPKT; 2026-11-20: was a forced match, its
 * identity asm between the two words dropped by the owner's rule of 2026-11-19).
 * Pushes two 128-bit words on the GIF packet at dma_cursor after making room for them: a GIF tag (NLOOP 1, EOP, one
 * register, the A+D register descriptor 0xe) and the A+D write of `alpha` to the GS register ALPHA_1 (0x42)
 * (verified: disassembly; the register names inferred from the GS manual). The 128-bit words are built with pcpyld,
 * which GCC has no operator for: the halves are kept in `hi` and `lo` and a small macro joins them (as RenderWare's
 * own headers do, inferred). The words are pushed by ADDTOPKT below. */
#include "movie.h"
#include "shadow.h"

typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))
/* One quadword on the packet at dma_cursor: high half h, low half l (uses the caller's lo, hi and word), as a
 * do { } while (0) macro the way RenderWare's packet macro is written; the second word's 0x42 then stays after
 * the first store, as in the original (written out without the macro body, GCC hoists it: 5 words off). */
#define ADDTOPKT(h, l) do { lo = (l); hi = (h); MAKE128(word, hi, lo); *((u128 *)dma_cursor)++ = word; } while (0)

void gs_push_alpha_1(unsigned long alpha)
{
    u128 word;
    unsigned long hi;
    unsigned long long lo;

    rwsky_dma_ensure_packet_space(1, -2);
    ADDTOPKT(14UL, 0x1000000000008001UL);
    ADDTOPKT(0x42UL, alpha);
}
