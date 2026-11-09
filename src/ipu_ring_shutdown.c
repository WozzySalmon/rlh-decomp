/* ipu_ring_shutdown 0x163200: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Stops the bitstream DMA (channel 4, CHCR 5 through ipu_to_dma_start_chcr), clears channel 4's QWC, MADR and TADR,
 * deletes the ring's semaphore; returns 1 (verified: disassembly). */
#include "ipu.h"

#define D4_MADR (*(volatile unsigned int *)0x1000b410)
#define D4_QWC (*(volatile unsigned int *)0x1000b420)
#define D4_TADR (*(volatile unsigned int *)0x1000b430)

int ipu_ring_shutdown(IpuRing *ring)
{
    ipu_to_dma_start_chcr(5);
    D4_QWC = 0;
    D4_MADR = 0;
    D4_TADR = 0;
    DeleteSema(ring->sema);
    return 1;
}
