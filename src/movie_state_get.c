/* movie_state_get 0x163898: Returns the state word (verified). */
#include "movie.h"

int movie_state_get(MovieMpeg *mpeg)
{
    return mpeg->state;
}
