/* ipu_save_dma_state 0x162de0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Under the ring's semaphore, stops the bitstream DMA and saves the state a later restore needs (verified:
 * disassembly): clears the ring's active flag, stops channel 4 (CHCR 5 through ipu_to_dma_start_chcr; inferred:
 * stop), saves channel 4's MADR, TADR, QWC and CHCR, waits until IPU_CTRL's busy bits (0xf0) clear, stops channel 3
 * (CHCR 0), and saves channel 3's MADR, QWC and CHCR and the IPU's BP and CTRL. Returns 1. */
#include "ipu.h"

#define D3_CHCR (*(volatile unsigned int *)0x1000b000)
#define D3_MADR (*(volatile unsigned int *)0x1000b010)
#define D3_QWC (*(volatile unsigned int *)0x1000b020)
#define D4_CHCR (*(volatile unsigned int *)0x1000b400)
#define D4_MADR (*(volatile unsigned int *)0x1000b410)
#define D4_QWC (*(volatile unsigned int *)0x1000b420)
#define D4_TADR (*(volatile unsigned int *)0x1000b430)
#define IPU_CTRL (*(volatile unsigned int *)0x10002010)
#define IPU_BP (*(volatile unsigned int *)0x10002020)

int ipu_save_dma_state(IpuRing *ring)
{
    WaitSema(ring->sema);
    ring->active = 0;
    ipu_to_dma_start_chcr(5);
    ring->saved_d4_madr = D4_MADR;
    ring->saved_d4_tadr = D4_TADR;
    ring->saved_d4_qwc = D4_QWC;
    ring->saved_d4_chcr = D4_CHCR;
    while (IPU_CTRL & 0xf0)
        ;
    ipu_from_dma_start_chcr(0);
    ring->saved_d3_madr = D3_MADR;
    ring->saved_d3_qwc = D3_QWC;
    ring->saved_d3_chcr = D3_CHCR;
    ring->saved_ipu_bp = IPU_BP;
    ring->saved_ipu_ctrl = IPU_CTRL;
    SignalSema(ring->sema);
    return 1;
}
