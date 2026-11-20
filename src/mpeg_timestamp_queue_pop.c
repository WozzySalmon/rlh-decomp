/* mpeg_timestamp_queue_pop 0x163558: UNCHECKED (match_check.py: NO MATCH, 37 words differ, ours 99 words, original
 * 99; most of its values sit in other registers (the used count, the sector size, the head and tail, the count and
 * the start), and the entry block's loads are in another order; 2026-11-20: was a forced match, its nine register
 * pins, four empty asms and two volatile casts dropped by the owner's rule of 2026-11-19). The forced match's notes: the C shape: the
 * tail load read before the loop's guard so the delay-slot filler gives it the branch's slot, the records base and
 * pos+size as locals with an empty asm holding the original's order, and one empty asm on the count load to
 * schedule it before the start subu.
 * Works out where the IPU has read up to in the bitstream ring (channel 4's MADR, less the 16-byte units still in
 * the IPU's FIFO per IPU_BP, plus the bytes consumed in the saved BP's current quadword, as an offset into the ring),
 * then under the ring's semaphore looks through the timestamp records (oldest first) for the one whose range
 * (field_10, field_14 bytes) covers that offset. Copies its two timestamps to *out (both -1 when none), marks the
 * record unused (-1, -1) and drops stamp_head by one (not below 0). Returns 1 (verified: disassembly; the reading
 * is inferred).
 * The nudges: `size`, `start`, `used`, `head0` carry the original's s3, t4, s1, t2; `count` is pinned to $8 (and
 * `tail0` to $4) so the loads land in t0/a0; `neg` and `buffer` share $2, where the original keeps both; `cc` exists
 * only as the output of one empty asm, which lengthens the count load's chain by one so the scheduler issues it
 * before the `start` subu; a second empty asm holds `stamps` and `count` before `pos + size`, which is the
 * original's order; the two empty asms on `found` keep it in s4. */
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
    head0 = ring->stamp_head;
    buffer = (unsigned int)ring->buffer;
    pos = (madr + (used >> 3) + size - buffer) % size;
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
