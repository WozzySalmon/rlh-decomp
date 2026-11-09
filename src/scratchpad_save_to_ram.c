/* scratchpad_save_to_ram 0x156da8: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 22 words, original 22; the buffer's address: the original builds it as lui v0 / addiu v1,v0,lo (two registers), ours as lui v1 / addiu v1,v1,lo).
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
