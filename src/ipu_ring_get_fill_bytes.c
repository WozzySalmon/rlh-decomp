/* ipu_ring_get_fill_bytes 0x163258: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Under the ring's semaphore, the bytes in the ring: used sectors * 2048 + the partial sector's bytes (inferred from
 * the field names; the arithmetic is verified). */
#include "ipu.h"

int ipu_ring_get_fill_bytes(IpuRing *ring)
{
    int bytes;
    WaitSema(ring->sema);
    bytes = (ring->used_sectors << 11) + ring->partial_bytes;
    SignalSema(ring->sema);
    return bytes;
}
