/* movie_state_exchange 0x1638a0: Stores a new state word and returns the old one (verified). */
#include "movie.h"

int movie_state_exchange(MovieMpeg *mpeg, int state)
{
    int old = mpeg->state;
    mpeg->state = state;
    return old;
}
