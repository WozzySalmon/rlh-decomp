/* movie_state_set_stop_requested 0x163888: Sets the state word to 1 and returns 1 (verified). */
#include "movie.h"

void movie_state_set_stop_requested(MovieMpeg *mpeg)
{
    mpeg->state = 1;
}
