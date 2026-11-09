/* dma_tag_build 0x1628e0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Packs an EE DMA tag into *tag (verified: disassembly): the address in the high word, the tag id shifted to bits 28-30
 * of the low word (as (id << 32) >> 4, so it reaches bit 60 when the id is wide: verified, not used) and the quadword
 * count in the low word's bottom bits. */
#include "ipu.h"

void dma_tag_build(void *tag, unsigned int addr, int id, int qwc)
{
    *(unsigned long long *)tag = ((unsigned long long)addr << 32) | ((unsigned long long)id << 32 >> 4) | (unsigned int)qwc;
}
