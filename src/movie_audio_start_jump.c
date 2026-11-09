/* movie_audio_start_jump 0x156738: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * An eight-byte jump into movie_audio_start (verified: j + delay slot). */
#include "movie_audio.h"

void movie_audio_start_jump(MovieAudio *m)
{
    movie_audio_start(m);
}
