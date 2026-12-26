/* movie_audio_ring_is_full 0x1568a8: Nonzero when the +0x54 counter is not below the size (inferred). */
#include "movie_audio.h"

int movie_audio_ring_is_full(MovieAudio *m)
{
    return !(m->bytes_sent < m->size);
}
