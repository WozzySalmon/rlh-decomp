/* movie_state_exchange 0x1638a0: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Stores a new state word and returns the old one (verified). */
#include "movie.h"

int movie_state_exchange(MovieMpeg *mpeg, int state)
{
    int old = mpeg->state;
    mpeg->state = state;
    return old;
}
