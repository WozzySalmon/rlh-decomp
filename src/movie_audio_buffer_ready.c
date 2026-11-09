/* movie_audio_buffer_ready 0x158fc8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * 1 when the movie has no soundtrack (the flag at 0x40f9ec is 0), otherwise whether the soundtrack's ring is full
 * (movie_audio_ring_is_full on the stream record at 0x2dbf78). The flag is this file's own gp-relative word
 * (verified: disassembly; role of the flag inferred). */
#include "movie.h"
#include "ring_buffer.h"

OWN(0x40f9ec, int movie_has_audio);

int movie_audio_buffer_ready(void)
{
    if (movie_has_audio)
        return movie_audio_ring_is_full(&movie_audio_stream);
    return 1;
}
