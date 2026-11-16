/* movie_save_scratchpad 0x1580a8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since
 * FlushCache is declared void (scratchpad.h); found by decomp-permuter).
 * copies the 16 KB scratchpad (0x70000000) byte by byte into the RAM buffer at
 * 0x418fc0, flushing the data cache before and after (verified: disassembly). */
#include "scratchpad.h"

void movie_save_scratchpad(void)
{
    char *src;
    char *dst;
    int i;

    src = SCRATCHPAD;
    FlushCache(0);
    dst = movie_scratchpad_copy;
    for (i = 0x3fff; i >= 0; i--)
        *dst++ = *src++;
    FlushCache(0);
}
