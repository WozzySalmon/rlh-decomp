/* ipu_ring_commit_bytes 0x162bb0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Under the ring's semaphore, adds `bytes` just written to the partial-sector count and to the running byte total
 * (verified: disassembly). */
#include "ipu.h"

void ipu_ring_commit_bytes(IpuRing *ring, int bytes)
{
    WaitSema(ring->sema);
    ring->partial_bytes += bytes;
    ring->total_bytes += bytes;
    SignalSema(ring->sema);
}
