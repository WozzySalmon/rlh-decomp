/* scratchpad_save_to_ram 0x156da8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since
 * FlushCache is declared void (scratchpad.h); found by decomp-permuter).
 * copies the 16 KB scratchpad (0x70000000) byte by byte into the RAM buffer at
 * 0x414fc0, flushing the data cache before and after (verified: disassembly). */
#include "scratchpad.h"

void scratchpad_save_to_ram(void)
{
    char *src;
    char *dst;
    int i;

    src = SCRATCHPAD;
    FlushCache(0);
    dst = scratchpad_ram_copy;
    for (i = 0x3fff; i >= 0; i--)
        *dst++ = *src++;
    FlushCache(0);
}
