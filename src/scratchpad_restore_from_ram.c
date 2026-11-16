/* scratchpad_restore_from_ram 0x156e00: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since
 * FlushCache is declared void (scratchpad.h); found by decomp-permuter).
 * copies the RAM buffer at 0x414fc0 back byte by byte into the 16 KB scratchpad (0x70000000),
 * flushing the data cache before and after (verified: disassembly). */
#include "scratchpad.h"

void scratchpad_restore_from_ram(void)
{
    char *src;
    char *dst;
    int i;

    dst = SCRATCHPAD;
    FlushCache(0);
    src = scratchpad_ram_copy;
    for (i = 0x3fff; i >= 0; i--)
        *dst++ = *src++;
    FlushCache(0);
}
