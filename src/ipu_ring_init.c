/* ipu_ring_init 0x162908: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets up the bitstream ring record (verified: disassembly): the buffer, the tag list (uncached: address masked to 28
 * bits | 0x20000000), the byte size (sectors * 2048), the sector count and the timestamp queue; creates the ring's
 * semaphore (max 1, initial 1: inferred from the two words stored), resets the ring and clears the byte total.
 * Returns 1. */
#include "ipu.h"

int ipu_ring_init(IpuRing *ring, char *buffer, unsigned int tags, int sector_count, IpuStamp *stamps, int stamp_count)
{
    SemaParam sema;

    tags = (tags & 0xfffffff) | 0x20000000;
    ring->buffer = buffer;
    ring->tags = (char *)tags;
    ring->size_bytes = sector_count << 11;
    ring->stamps = stamps;
    ring->stamp_count = stamp_count;
    sema.init_count = 1;
    sema.max_count = 1;
    ring->sector_count = sector_count;
    ring->sema = CreateSema(&sema);
    ipu_ring_reset(ring);
    ring->total_bytes = 0;
    return 1;
}
