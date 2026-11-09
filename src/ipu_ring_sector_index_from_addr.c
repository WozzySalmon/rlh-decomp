/* ipu_ring_sector_index_from_addr 0x1627d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Turns an address inside the bitstream ring into a sector index ((addr - buffer) / 2048); the address just past the
 * last sector (the tag list's end, tags + sector_count * 16 + 16, masked to 28 bits) gives 0 (verified: disassembly). */
#include "ipu.h"

int ipu_ring_sector_index_from_addr(IpuRing *ring, unsigned int addr)
{
    unsigned int end = (ring->sector_count * 16 + (unsigned int)ring->tags + 16) & 0xfffffff;

    if (addr == end)
        return 0;
    return (addr - (unsigned int)ring->buffer) >> 11;
}
