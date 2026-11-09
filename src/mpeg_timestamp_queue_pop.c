/* mpeg_timestamp_queue_pop 0x163558: UNCHECKED (match_check.py: NO MATCH, 37 words differ, ours 99 words, original 99; the instructions are the original's apart from register choice: the original has the ring in s2 and the size in s3, ours the reverse, and (start + count) is re-added each iteration there).
 * Works out where the IPU has read up to in the bitstream ring (channel 4's MADR, less the 16-byte units still in the
 * IPU's FIFO per IPU_BP, plus the bytes consumed in the saved BP's current quadword, as an offset into the ring), then
 * under the ring's semaphore looks through the timestamp records (oldest first) for the one whose range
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
    int used = (int)(ring->saved_ipu_bp & 0x7f) >> 3;
    int size = ring->sector_count << 11;
    int pos;
    int i;
    int head0;
    int count;
    int start;
    int index;
    IpuStamp *stamps;
    IpuStamp *rec;

    madr -= (((bp >> 16) & 3) + ((bp >> 8) & 0xf)) << 4;
    WaitSema(ring->sema);
    out->second = -1;
    out->first = -1;
    pos = (madr + used + size - (unsigned int)ring->buffer) % size;
    head0 = ring->stamp_head;
    count = ring->stamp_count;
    start = ring->stamp_tail - head0;
    stamps = ring->stamps;
    for (i = 0; i < head0 && !found; i++) {
        index = (start + i + count) % count;
        rec = &stamps[index];
        if ((pos + size - rec->field_10) % size < rec->field_14) {
            found = 1;
            out->first = rec->first;
            ring->stamp_head -= ring->stamp_head < 2 ? ring->stamp_head : 1;
            out->second = rec->second;
            rec->second = -1;
            rec->first = -1;
        }
    }
    SignalSema(ring->sema);
    return 1;
}
