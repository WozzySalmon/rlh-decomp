/* movie_audio_start 0x1566c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets the SPU input volume to maximum, starts the streaming transfer from the movie's IOP buffer via a libsd
 * remote call (size rounded down to 1 KB; verified), and sets state 2 (verified). Trial: research/matching-trial. */
#include "movie_audio.h"

void movie_audio_start(MovieAudio *m)
{
    spu_set_input_volume(0x7fff);
    sceSdRemote(1, 0x80e0, 0, 19, m->buffer_base, (m->size / 1024) * 1024, m->buffer_base + m->buffer_offset);
    m->state = 2;
}
