/* mpeg_timestamp_queue_pop 0x163558: UNCHECKED (match_check.py: NO MATCH, 31 words differ, ours 99 words, original
 * 99; the ring, size, out and found registers, and the stamps/tail0 pair in the loop).
 * Plain C gets to 31 by
 * computing the buffer and `pos` before reading `stamp_head`; that puts the -1 stores, the `sra`, the count check and
 * the loop's loads in the original's order. The rest is register allocation (2026-11-20).
 * Works out where the IPU has read up to in the bitstream ring (channel 4's MADR, less the 16-byte units still in
 * the IPU's FIFO per IPU_BP, plus the bytes consumed in the saved BP's current quadword, as an offset into the ring),
 * then under the ring's semaphore looks through the timestamp records (oldest first) for the one whose range
 * (field_10, field_14 bytes) covers that offset. Copies its two timestamps to *out (both -1 when none), marks the
 * record unused (-1, -1) and drops stamp_head by one (not below 0). Returns 1 (verified: disassembly; the reading
 * is inferred).
 * The forced version (2026-11-17, its pins and asms removed by the owner's rule of 2026-11-19) used pins for
 * `size` (s3), `start` (t4), `used` (s1), `head0` (t2), `count` (t0), `tail0` (a0) and the shared $2 of `neg` and
 * `buffer`; its four empty asms held the load order and `found` (s4). The plain C here keeps `used` in s1 and the
 * tail in t2, but has ring and size in the opposite callee-saved registers and out and found swapped. */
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
    int sectors = ring->sector_count;
    int size = sectors << 11;
    long long neg;
    unsigned int buffer;
    int pos;
    int i;
    int head0;
    int count;
    int start;
    int cc;
    int index;
    int psize;
    IpuStamp *stamps;
    int tail0;
    IpuStamp *rec;

    madr -= (((bp >> 16) & 3) + ((bp >> 8) & 0xf)) << 4;
    WaitSema(ring->sema);
    neg = -1;
    out->first = neg;
    out->second = neg;
    buffer = (unsigned int)ring->buffer;
    pos = (madr + (used >> 3) + size - buffer) % size;
    head0 = ring->stamp_head;
    i = 0;
    tail0 = ring->stamp_tail;
    if (head0 > 0) {
        count = ring->stamp_count;
        start = tail0 - head0;
        stamps = ring->stamps;
        psize = pos + size;
        for (; i < head0 && !found; i++) {
            index = (start + ring->stamp_count + i) % ring->stamp_count;
            rec = &stamps[index];
            if ((psize - rec->field_10) % size < rec->field_14) {
                found = 1;
                out->first = rec->first;
                ring->stamp_head -= ring->stamp_head < 2 ? ring->stamp_head : 1;
                out->second = rec->second;
                rec->first = -1;
                rec->second = -1;
            }
        }
    }
    SignalSema(ring->sema);
    return 1;
}
