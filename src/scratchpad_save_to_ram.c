/* scratchpad_save_to_ram 0x156da8: Copies the 16 KB scratchpad (0x70000000) byte by byte into the RAM buffer at
 * 0x414fc0, flushing the data cache before and after (verified: disassembly).
 * Written this way to match: FlushCache is declared void (scratchpad.h). */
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
