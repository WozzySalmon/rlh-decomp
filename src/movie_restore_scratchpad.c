/* movie_restore_scratchpad 0x158100: Copies the saved 16 KB scratchpad image (0x418fc0) back byte by byte to the
 * scratchpad (0x70000000), flushing the data cache before and after (verified: disassembly).
 * Written this way to match: FlushCache is declared void (scratchpad.h). */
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
