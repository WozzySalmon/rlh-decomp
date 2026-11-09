/* movie_init_debug_print 0x1579c0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * prints a fixed debug message during game init (verified: disassembly). */
#include "movie.h"
#include "system.h"

void movie_init_debug_print(void)
{
    debug_printf("FileInit() successful\n");
}
