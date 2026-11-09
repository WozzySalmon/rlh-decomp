/* movie_audio_ring_read_spans 0x156a78: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * From the read position, how much of the IOP buffer to copy for a playback position: the amount is
 * (position + size - read_pos - 1024) modulo size, rounded down to 1 KB, as one span or, when it wraps the end of
 * the buffer, two (verified from the words; names inferred). Results: pointer 1, length 1, pointer 2, length 2. */
#include "movie_audio.h"

void movie_audio_ring_read_spans(int *p1, int *n1, int *p2, int *n2, MovieAudio *m, int position)
{
    int amount;

    amount = (position + m->size - m->read_pos - 1024) % m->size;
    amount = (amount / 1024) * 1024;
    if (!(m->size - m->read_pos < amount)) {
        *p1 = m->buffer_base + m->read_pos;
        *n1 = amount;
        *p2 = 0;
        *n2 = 0;
    } else {
        *p1 = m->buffer_base + m->read_pos;
        *n1 = m->size - m->read_pos;
        *p2 = m->buffer_base;
        *n2 = amount - (m->size - m->read_pos);
    }
}
