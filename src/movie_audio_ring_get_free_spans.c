/* movie_audio_ring_get_free_spans 0x156788: UNCHECKED (match_check.py: NO MATCH, 13 words differ, ours 40 words,
 * original 40; the if-arm's prefix pointer adds 4 to m where the original adds it to the fill, and the ring
 * pointer's register and the wrap arm's load order still differ).
 * Where the next bytes of the movie audio go: before the ring is primed (state 0), the rest of the 40-byte prefix
 * and then the whole ring; afterwards the free space, as one span or, when it wraps, two (verified from the words;
 * the names are inferred). Results: pointer 1 and length 1, pointer 2 and length 2 (0 when unused). */
#include "movie_audio.h"

void movie_audio_ring_get_free_spans(MovieAudio *m, int *p1, int *n1, int *p2, int *n2)
{
    int fill, write_pos, avail, to_end, ring;

    if (m->state == 0) {
        fill = m->prefix_fill;
        *n1 = 40 - fill;
        *p1 = (int)m + (int)(fill + 4);
        *n2 = m->ring_size;
        *p2 = m->ring_data;
    } else {
        ring = m->ring_data;
        avail = m->ring_size - m->bytes_written;
        write_pos = m->write_pos;
        to_end = m->ring_size - write_pos;
        if (avail <= to_end) {
            *n1 = avail;
            *n2 = 0;
            *p1 = ring + write_pos;
            *p2 = 0;
        } else {
            *n1 = to_end;
            *p1 = ring + write_pos;
            *p2 = m->ring_data;
            *n2 = avail - (m->ring_size - m->write_pos);
        }
    }
}
