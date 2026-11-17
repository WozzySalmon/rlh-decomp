/* ipu_ring_refill_after_nodata 0x162c00: UNCHECKED (match_check.py: NO MATCH, 9 words differ, ours 120 words,
 * original 120; the flow, the prologue and every tag build match word for word but for the loop's last four words
 * and five around the loop head: the original builds (tag + 1) % sector_count in v1/a0 and copies it into s0 in the
 * back edge's delay slot where ours does the whole sum in s0 (so its loop compare takes v1, the original's a1), the
 * original compares i with new_sectors - 1 before it loads the two pointers and ours loads the tag pointer first,
 * and the if's false branch lands on the loop's own guard in the original where ours jumps past it to the block's
 * end).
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
 * The source shapes the original's registers need. The tag index is pinned to s0 and the loop counter to s1 (nudges:
 * the allocator rotates the ring, the tag and the counter by one without them, and with them pinned the ring lands
 * in s2 by itself). The used count, the tag's sum, the last sector's index and the loop's id are named locals, and
 * the statements are in the original's order (the read-sector update first, the tag's sum from the new read sector
 * and the used count), which is what puts the subu before the div and builds the count - 1 in v0. The empty asm
 * after built = 1 keeps the loop's i = 0 below the first tag call, where the original has it (reorg then fills the
 * blez's delay slot with it instead of making the branch likely), and the two pointers are read through a volatile
 * view each pass, which is the original's reloading (loop.c hoists plain reads out of the loop). The tags and buffer
 * pointers are pinned to v1 and v0 inside the loop body (nudges: the original's, and no call separates the read
 * from the call that uses them). */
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
    register int tag asm("$16");   /* nudge: the original keeps the tag index in s0 */
    register int i asm("$17");     /* nudge: the original keeps the loop counter in s1 */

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
        __asm__ __volatile__("");   /* nudge: keeps the loop's i = 0 below the tag call, as the original's */
        for (i = 0; i < new_sectors; i++) {
            register char *tags asm("$3");     /* nudge: the original's tag pointer is in v1 here */
            register char *buffer asm("$2");   /* nudge: and its buffer pointer in v0 */
            int id;

            id = i == new_sectors - 1 ? 0 : 3;
            /* the original reloads both pointers every pass (a volatile view stops loop.c hoisting them) */
            tags = *(char *volatile *)&ring->tags;
            buffer = *(char *volatile *)&ring->buffer;
            dma_tag_build(tags + (tag << 4), (unsigned int)(buffer + (tag << 11)), id, 128);
            tag = (tag + 1) % ring->sector_count;
        }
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
