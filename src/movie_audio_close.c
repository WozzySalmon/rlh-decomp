/* movie_audio_close 0x156740: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Stops the movie audio and resets the record's state and counters to zero (verified). */
#include "movie_audio.h"

void movie_audio_close(MovieAudio *m)
{
    movie_audio_stop(m);
    m->state = 0;
    m->prefix_fill = 0;
    m->write_pos = 0;
    m->bytes_written = 0;
    m->bytes_total = 0;
    m->bytes_sent = 0;
    m->read_pos = 0;
    m->buffer_offset = 0;
}
