/* movie_sound_resume 0x158af0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Resumes all sound after a movie: a tail call of sound_resume_all(1) (verified). */
#include "movie.h"
#include "screen.h"

void movie_sound_resume(void)
{
    sound_resume_all(1);
}
