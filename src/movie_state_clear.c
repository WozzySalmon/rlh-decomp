/* movie_state_clear 0x163828: Clears the state word (verified). */
#include "movie.h"

void movie_state_clear(MovieMpeg *mpeg)
{
    mpeg->state = 0;
}
