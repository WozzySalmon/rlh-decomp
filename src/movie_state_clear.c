/* movie_state_clear 0x163828: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Clears the state word (verified). */
#include "movie.h"

void movie_state_clear(MovieMpeg *mpeg)
{
    mpeg->state = 0;
}
