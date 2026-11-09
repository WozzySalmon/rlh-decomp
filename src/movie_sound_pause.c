/* movie_sound_pause 0x158af8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Pauses all sound before a movie: a tail call of sound_pause_all(1) (verified). */
#include "movie.h"
#include "screen.h"

void movie_sound_pause(void)
{
    sound_pause_all(1);
}
