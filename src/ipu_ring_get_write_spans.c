/* ipu_ring_get_write_spans 0x162ac8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * used sectors plus 2 and the wrap arm's buffer pointer are kept in locals and the first arm stores len1 before
 * len2).
 * Under the ring's semaphore, works out where the next bytes of the bitstream may be written (verified:
 * disassembly; roles inferred): the free bytes are (sector_count - used - 2) sectors less the partial sector's bytes;
 * they start at ((read + used) * 2048 + partial) mod size. If they fit before the end of the buffer, the first span
 * is all of them and the second is empty; otherwise the first runs to the end and the second wraps to the buffer's
 * start. */
#include "ipu.h"

void ipu_ring_get_write_spans(IpuRing *ring, char **ptr1, int *len1, char **ptr2, int *len2)
{
    int free_bytes;
    int used_plus_2;
    char *buffer;
    int start;
    int to_end;

    WaitSema(ring->sema);
    /* nudge: the used sectors plus 2 are kept in a local (the original adds them once into a register), and the
       buffer pointer in the wrap arm is copied to a local that serves both spans; the first arm stores the first
       length before the second (the original's order of stores) */
    free_bytes = ((ring->sector_count - (used_plus_2 = ring->used_sectors + 2)) << 11) - ring->partial_bytes;
    start = ((ring->read_sector + ring->used_sectors) << 11) + ring->partial_bytes;
    start = start % ring->size_bytes;
    to_end = ring->size_bytes - start;
    if (!(to_end < free_bytes)) {
        *len1 = free_bytes;
        *len2 = 0;
        *ptr1 = ring->buffer + start;
        *ptr2 = 0;
    } else {
        *len1 = to_end;
        *ptr1 = (buffer = ring->buffer) + start;
        *ptr2 = buffer;
        *len2 = free_bytes - (ring->size_bytes - start);
    }
    SignalSema(ring->sema);
}
