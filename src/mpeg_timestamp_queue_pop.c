/* mpeg_timestamp_queue_pop 0x163558: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 99 words, original
 * 99; from batch r1468. The instructions are the original's apart from schedule: the tail load and the count load
 * sit at the end of block 0 (0xa0, 0xa8), where the original has them after the loop's entry test (0xb4, 0xb8),
 * which also moves `daddu t1,zero,zero` from 0xb0 to 0xa0. Reading them inside the loop moves them there, but the
 * buffer load and the divide's trap check then move (31 and 66 words).
 * The nudges: `size`, `start`, `used`, `head0` carry the original's s3, t4, s1, t2; `count` is pinned to $8 though
 * it is otherwise unused, because GCC keeps every write to a hard-register variable and so the load appears in t0
 * as in the original; the two identity asms on `buffer` raise its load's priority to 6, so it is scheduled before
 * the `% size` trap check as in the original; the volatile reads keep the original's load order).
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
    register int used asm("$17") = *(volatile unsigned int *)&ring->saved_ipu_bp & 0x7f;
    register int sectors asm("$5") = *(volatile int *)&ring->sector_count;
    register int size asm("$19") = sectors << 11;
    unsigned int buffer;
    int pos;
    int i;
    register int head0 asm("$10"); /* nudge: t2 holds head0 in the original */
    register int count asm("$8"); /* nudge: t0 holds stamp_count */
    register int start asm("$12");
    int index;
    register int tail0 asm("$4");
    IpuStamp *rec;

    madr -= (((bp >> 16) & 3) + ((bp >> 8) & 0xf)) << 4;
    WaitSema(ring->sema);
    out->first = -1;
    out->second = -1;
    head0 = ring->stamp_head;
    buffer = (unsigned int)ring->buffer;
    asm("" : "=&r"(buffer) : "0"(buffer)); /* nudge: two more steps in the buffer load's chain */
    asm("" : "=&r"(buffer) : "0"(buffer));
    pos = (madr + (used >> 3) + size - buffer) % size;
    i = 0;
    count = ring->stamp_count;
    tail0 = ring->stamp_tail;
    start = tail0 - head0;
    for (; i < head0 && !found; i++) {
        index = (start + ring->stamp_count + i) % ring->stamp_count;
        rec = &ring->stamps[index];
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
