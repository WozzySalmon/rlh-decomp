/* movie_audio_ring_commit_write 0x156828: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Records `count` bytes written: before the ring is primed (state 0) they go first into the 40-byte prefix (state
 * becomes 1 when it is full), the rest into the ring; the ring's write position advances modulo its size and the
 * two running totals grow by the count (verified from the words; names inferred). */
#include "movie_audio.h"

void movie_audio_ring_commit_write(MovieAudio *m, unsigned int count)
{
    unsigned int room, n, rest;

    if (m->state == 0) {
        room = 40 - m->prefix_fill;
        n = room < count ? room : count;
        m->prefix_fill += n;
        if (m->prefix_fill >= 40)
            m->state = 1;
        rest = count - n;
    } else
        rest = count;
    m->write_pos = (m->write_pos + (int)rest) % m->ring_size;
    m->bytes_written += rest;
    m->bytes_total += rest;
}
