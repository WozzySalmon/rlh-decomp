/* movie_table_init 0x158158: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Clears the 208-entry movie name table (movie_names, 0x2dbb48 to 0x2dbe84) from the top down, then names movie 1
 * "fmv/dm_intro.pss" and movie 2 "fmv/intro.pss" (verified: disassembly and the strings at 0x3f7180 and 0x3f7198). */
#include "movie.h"
#include "timer.h"

void movie_table_init(void)
{
    int i;

    for (i = 207; i >= 0; i--)
        movie_names[i] = 0;
    movie_names[1] = "fmv/dm_intro.pss";
    movie_names[2] = "fmv/intro.pss";
}
