/* ipu_to_dma_start_chcr 0x162878: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Writes DMA channel 3's (IPU from) control word with interrupts off and the DMAC held (D_ENABLEW bit 16 set around
 * the write, restored after; verified: disassembly). */
#include "ipu.h"
#include "movie_queue.h"

#define D_ENABLER (*(volatile unsigned int *)0x1000f520)
#define D_ENABLEW (*(volatile unsigned int *)0x1000f590)
#define D4_CHCR (*(volatile unsigned int *)0x1000b400)

void ipu_to_dma_start_chcr(unsigned int chcr)
{
    DIntr();
    D_ENABLEW = D_ENABLER | 0x10000;
    D4_CHCR = chcr;
    D_ENABLEW = D_ENABLER & 0xfffeffff;
    EIntr();
}
