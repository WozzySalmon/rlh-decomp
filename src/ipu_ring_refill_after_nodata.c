/* ipu_ring_refill_after_nodata 0x162c00: byte for byte the original's (match_check.py: MATCH).
 * The decoder ran out of data (verified: disassembly; roles inferred). Under the ring's semaphore: if the ring is not
 * active, returns 0 (without signalling the semaphore: verified). Else stops channel 4, reads its CHCR and MADR,
 * works out how many sectors the IPU consumed (the MADR's sector index less the first sector in use, modulo the
 * sector count), gives them back to the ring (first sector advances, used count falls), and turns the whole sectors
 * of data written since (partial bytes / 2048) into DMA tags: the tag before the first new one is re-written as a
 * "next" tag (id 3), and the new ones follow, the last with id 0 (end). If any sectors are still in use, restarts
 * channel 4 (when tags were built, CHCR is rebuilt as (CHCR & 0xfffffff) | 0x30000000; either way | 0x100 starts it).
 * Returns 1. */
#include "ipu.h"

#define D4_CHCR (*(volatile unsigned int *)0x1000b400)
#define D4_MADR (*(volatile unsigned int *)0x1000b410)

int ipu_ring_refill_after_nodata(IpuRing *ring)
{
    int built = 0;
    unsigned int chcr;
    int consumed;
    int used;
    int total;
    int last;
    int before;
    int new_sectors;
    int first_tag;
    int tag;
    int i;

    WaitSema(ring->sema);
    if (!ring->active)
        return 0;
    ipu_to_dma_start_chcr(5);
    chcr = D4_CHCR;
    consumed = (ipu_ring_sector_index_from_addr(ring, D4_MADR) + ring->sector_count - ring->read_sector)
               % ring->sector_count;
    ring->read_sector = (ring->read_sector + consumed) % ring->sector_count;
    used = ring->used_sectors - consumed;
    ring->used_sectors = used;
    total = ring->read_sector + used;
    /* nudge: keeping the initial tag index single-def before the loop puts mfhi straight into s0. */
    first_tag = total % ring->sector_count;
    new_sectors = ring->partial_bytes / 2048;
    ring->partial_bytes -= new_sectors * 2048;
    if (new_sectors > 0) {
        last = ring->sector_count - 1;
        before = (total + last) % ring->sector_count;
        dma_tag_build(ring->tags + (before << 4), (unsigned int)(ring->buffer + (before << 11)), 3, 128);
        built = 1;
    }
    for (i = 0, tag = first_tag; i < new_sectors; i++) {
        int id = 3;

        if (i == new_sectors - 1)
            id = 0;
        dma_tag_build(ring->tags + (tag << 4), (unsigned int)(ring->buffer + (tag << 11)), id, 128);
        tag = (tag + 1) % ring->sector_count;
    }
    ring->used_sectors += new_sectors;
    if (ring->used_sectors != 0) {
        if (built)
            chcr = (chcr & 0xfffffff) | 0x30000000;
        ipu_to_dma_start_chcr(chcr | 0x100);
    }
    SignalSema(ring->sema);
    return 1;
}
