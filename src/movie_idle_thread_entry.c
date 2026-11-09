/* movie_idle_thread_entry 0x159310: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The entry of the movie's idle thread: yields forever (verified: disassembly). */
#include "movie.h"

void movie_idle_thread_entry(void)
{
    for (;;)
        thread_yield();
}
