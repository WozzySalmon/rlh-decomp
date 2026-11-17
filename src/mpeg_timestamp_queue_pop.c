/* mpeg_timestamp_queue_pop 0x163558: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the C shape:
 * the tail load read before the loop's guard so the delay-slot filler gives it the branch's slot, the records base
 * and pos+size as locals with an empty asm holding the original's order, and one empty asm on the count load to
 * schedule it before the start subu).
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
    register int used asm("$17") = *(volatile unsigned int *)&ring->saved_ipu_bp & 0x7f;
    register int sectors asm("$5") = *(volatile int *)&ring->sector_count;
    register int size asm("$19") = sectors << 11;
    register long long neg asm("$2");
    register unsigned int buffer asm("$2");
    int pos;
    int i;
    register int head0 asm("$10");
    register int count asm("$8");
    register int start asm("$12");
    int cc;
    int index;
    int psize;
    IpuStamp *stamps;
    register int tail0 asm("$4");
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
    asm("" : : "r"(found));
    asm("" : : "r"(found));
    tail0 = ring->stamp_tail;
    if (head0 > 0) {
        count = ring->stamp_count;
        asm volatile("" : "=r"(cc) : "r"(count)); /* nudge: the count load before the start subu */
        start = tail0 - head0;
        stamps = ring->stamps;
        asm volatile("" : : "r"(stamps), "r"(count)); /* nudge: the load order of the original's entry block */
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
