/* ipu_ring_get_write_spans 0x162ac8: UNCHECKED (match_check.py: NO MATCH, 29 words differ, ours 58 words, original 58; same instructions with the parameters in other callee-saved registers (original: ptr1 in s3, len2 in s2) and the loads of the ring fields in another order).
 * Under the ring's semaphore, works out where the next bytes of the bitstream may be written (verified:
 * disassembly; roles inferred): the free bytes are (sector_count - used - 2) sectors less the partial sector's bytes;
 * they start at ((read + used) * 2048 + partial) mod size. If they fit before the end of the buffer, the first span
 * is all of them and the second is empty; otherwise the first runs to the end and the second wraps to the buffer's
 * start. */
#include "ipu.h"

void ipu_ring_get_write_spans(IpuRing *ring, char **ptr1, int *len1, char **ptr2, int *len2)
{
    int free_bytes;
    int start;
    int to_end;

    WaitSema(ring->sema);
    free_bytes = ((ring->sector_count - (ring->used_sectors + 2)) << 11) - ring->partial_bytes;
    start = ((ring->read_sector + ring->used_sectors) << 11) + ring->partial_bytes;
    start = start % ring->size_bytes;
    to_end = ring->size_bytes - start;
    if (!(to_end < free_bytes)) {
        *len2 = 0;
        *len1 = free_bytes;
        *ptr1 = ring->buffer + start;
        *ptr2 = 0;
    } else {
        *len1 = to_end;
        *ptr1 = ring->buffer + start;
        *ptr2 = ring->buffer;
        *len2 = free_bytes - (ring->size_bytes - start);
    }
    SignalSema(ring->sema);
}
