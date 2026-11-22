/* mpeg_timestamp_queue_pop 0x163558: byte for byte the original's (match_check.py: MATCH, 2026-11-21, dropped
 * manually hoisted loop locals so GCC hoists ring->stamps and allocates s2..s5 in the original order).
 * Works out where the IPU has read up to in the bitstream ring (channel 4's MADR, less the 16-byte units still in
 * the IPU's FIFO per IPU_BP, plus the bytes consumed in the saved BP's current quadword, as an offset into the ring),
 * then under the ring's semaphore looks through the timestamp records (oldest first) for the one whose range
 * (field_10, field_14 bytes) covers that offset. Copies its two timestamps to *out (both -1 when none), marks the
 * record unused (-1, -1) and drops stamp_head by one (not below 0). Returns 1 (verified: disassembly; the reading
 * is inferred). */
#include "ipu.h"
#include "movie_queue.h"

#define D4_MADR (*(volatile unsigned int *)0x1000b410)
#define IPU_BP (*(volatile unsigned int *)0x10002020)

int mpeg_timestamp_queue_pop(void *queue, MovieTimestamp *out)
{
    IpuRing *ring = (IpuRing *)queue;
    int found = 0;
    unsigned int madr = D4_MADR;
    unsigned int bp = IPU_BP;
    int used = ring->saved_ipu_bp & 0x7f;
    int size = ring->sector_count << 11;
    unsigned int buffer;
    int pos;
    int i;
    int head0;
    int tail0;

    madr -= (((bp >> 16) & 3) + ((bp >> 8) & 0xf)) << 4;
    WaitSema(ring->sema);
    out->first = -1;
    out->second = -1;
    buffer = (unsigned int)ring->buffer;
    pos = (madr + (used >> 3) + size - buffer) % size;
    head0 = ring->stamp_head;
    tail0 = ring->stamp_tail;
    for (i = 0; i < head0 && !found; i++) {
        int index = (tail0 - head0 + ring->stamp_count + i) % ring->stamp_count;
        IpuStamp *rec = &ring->stamps[index];
        if ((pos + size - rec->field_10) % size < rec->field_14) {
            found = 1;
            out->first = rec->first;
            ring->stamp_head -= ring->stamp_head < 2 ? ring->stamp_head : 1;
            out->second = rec->second;
            rec->first = -1;
            rec->second = -1;
        }
    }
    SignalSema(ring->sema);
    return 1;
}
