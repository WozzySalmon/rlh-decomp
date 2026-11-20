/* ipu_ring_refill_after_nodata 0x162c00: UNCHECKED (match_check.py: NO MATCH, 87 words differ, ours 122 words,
 * original 120; without them the registers and the order of the loads and stores differ from +0x8 on (not looked
 * into further: a large difference, left for the matching pass); 2026-11-20: was a forced match, its four register
 * pins and four empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: the last-sector
 * xor stays first, an input asm keeps the id constant in place, and a volatile $2 clobber followed by an identity
 * on id puts movz before the two address adds while keeping a3 128 in the call delay slot.
 *
 * The decoder ran out of data (verified: disassembly; roles inferred). Under the ring's semaphore: if the ring is not
 * active, returns 0 (without signalling the semaphore: verified). Else stops channel 4, reads its CHCR and MADR,
 * works out how many sectors the IPU consumed (the MADR's sector index less the first sector in use, modulo the
 * sector count), gives them back to the ring (first sector advances, used count falls), and turns the whole sectors
 * of data written since (partial bytes / 2048) into DMA tags: the tag before the first new one is re-written as a
 * "next" tag (id 3), and the new ones follow, the last with id 0 (end). If any sectors are still in use, restarts
 * channel 4 (when tags were built, CHCR is rebuilt as (CHCR & 0xfffffff) | 0x30000000; either way | 0x100 starts it).
 * Returns 1.
 *
 * The source shapes the original's registers need. The tag index is pinned to s0: with it the ring lands in s2
 * by itself. The used count, the tag's sum, the last sector's index and the loop's id are named locals, and
 * the statements are in the original's order (the read-sector update first, the tag's sum from the new read sector
 * and the used count), which is what puts the subu before the div and builds the count - 1 in v0. The two pointers
 * are read through a volatile view each pass, which is the original's reloading (loop.c hoists plain reads out of
 * the loop). The tags and buffer pointers are pinned to v1 and v0 inside the loop body (nudges: the original's,
 * and no call separates the read from the call that uses them). */
#include "ipu.h"

static __inline__ char *ipu_reload_ptr(void *volatile *p)
{
    return *(char **)p;
}


#define D4_CHCR (*(volatile unsigned int *)0x1000b400)
#define D4_MADR (*(volatile unsigned int *)0x1000b410)

int ipu_ring_refill_after_nodata(IpuRing *ring)
{
    int built = 0;
    int cond;
    int t;
    int nx;
    unsigned int chcr;
    int consumed;
    int used;
    int total;
    int last;
    int before;
    int new_sectors;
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
    tag = total % ring->sector_count;
    new_sectors = ring->partial_bytes / 2048;
    ring->partial_bytes -= new_sectors * 2048;
    if (new_sectors > 0) {
        last = ring->sector_count - 1;
        before = (total + last) % ring->sector_count;

        dma_tag_build(ring->tags + (before << 4), (unsigned int)(ring->buffer + (before << 11)), 3, 128);
        built = 1;
    }
    for (i = 0; (cond = i < new_sectors); ) {
            char *tags;
            char *buffer;
            int id;
            int o4, o11;

            /* the original reloads both pointers every pass (a volatile view stops loop.c hoisting them) */
            tags = ipu_reload_ptr((void *volatile *)&ring->tags);
            buffer = ipu_reload_ptr((void *volatile *)&ring->buffer);
            id = 3;
            o4 = tag << 4;
            o11 = tag << 11;
            if ((i ^ (new_sectors - 1)) == 0) id = 0;
            dma_tag_build(tags + o4, (unsigned int)(buffer + o11), id, 128);
            i++;
            t = tag + 1;
            cond = i < new_sectors;
            nx = t % ring->sector_count;
             tag = nx;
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
