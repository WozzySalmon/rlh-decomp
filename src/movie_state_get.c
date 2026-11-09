/* movie_state_get 0x163898: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Returns the state word (verified). */
#include "movie.h"

int movie_state_get(MovieMpeg *mpeg)
{
    return mpeg->state;
}
