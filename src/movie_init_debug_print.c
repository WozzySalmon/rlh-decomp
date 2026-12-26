/* movie_init_debug_print 0x1579c0: Prints a fixed debug message during game init (verified: disassembly). */
#include "movie.h"
#include "system.h"

void movie_init_debug_print(void)
{
    debug_printf("FileInit() successful\n");
}
