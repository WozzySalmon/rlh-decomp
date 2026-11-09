/* ipu_ring_reset 0x162980: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Restarts the bitstream ring (verified: disassembly): marks it active, clears the sector and byte counters and the
 * timestamp queue (every record -1, -1, 0, 0), builds one DMA tag per 2 KB sector (id 3, 128 quadwords each, the last
 * 3 as well in the loop; inferred: the next-tag chain), then a final tag (id 2, no data) that points back at the tag
 * list, clears channel 4's QWC, points MADR at the ring and TADR at the tags, and starts the channel (CHCR 5).
 * Returns 1. */
#include "ipu.h"

#define D4_MADR (*(volatile unsigned int *)0x1000b410)
#define D4_QWC (*(volatile unsigned int *)0x1000b420)
#define D4_TADR (*(volatile unsigned int *)0x1000b430)

int ipu_ring_reset(IpuRing *ring)
{
    int i;

    ring->active = 1;
    ring->read_sector = 0;
    ring->used_sectors = 0;
    ring->partial_bytes = 0;
    ring->stamp_head = 0;
    ring->stamp_tail = 0;
    for (i = 0; i < ring->stamp_count; i++) {
        ring->stamps[i].field_14 = 0;
        ring->stamps[i].field_10 = 0;
        ring->stamps[i].first = -1;
        ring->stamps[i].second = -1;
    }
    for (i = 0; i < ring->sector_count; i++)
        dma_tag_build(ring->tags + (i << 4), ((i << 11) + (unsigned int)ring->buffer) & 0xfffffff, 3, 128);
    dma_tag_build(ring->tags + (i << 4), (unsigned int)ring->tags & 0xfffffff, 2, 0);
    D4_QWC = 0;
    D4_MADR = (unsigned int)ring->buffer & 0xfffffff;
    D4_TADR = (unsigned int)ring->tags & 0xfffffff;
    ipu_to_dma_start_chcr(5);
    return 1;
}
