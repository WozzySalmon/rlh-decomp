/* ipu_ring_round_up_2k 0x1632a8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Under the ring's semaphore, rounds the partial-sector byte count up to a multiple of 2048 (verified:
 * disassembly; the signed `/ 2048 * 2048` form). */
#include "ipu.h"

void ipu_ring_round_up_2k(IpuRing *ring)
{
    WaitSema(ring->sema);
    ring->partial_bytes = (ring->partial_bytes + 2047) / 2048 * 2048;
    SignalSema(ring->sema);
}
