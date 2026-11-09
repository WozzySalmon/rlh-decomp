/* movie_restore_scratchpad 0x158100: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 22 words, original 22; the address register: the original builds the buffer address with `lui v0` and `addiu v1,v0`, ours uses v1 for both).
 * Copies the saved 16 KB scratchpad image (0x418fc0) back byte by byte to the scratchpad (0x70000000),
 * flushing the data cache before and after (verified: disassembly). */
#include "movie.h"
#include "scratchpad.h"

void movie_restore_scratchpad(void)
{
    char *src;
    char *dst;
    int i;

    dst = SCRATCHPAD;
    FlushCache(0);
    src = movie_scratchpad_copy;
    for (i = 0x3fff; i >= 0; i--)
        *dst++ = *src++;
    FlushCache(0);
}
