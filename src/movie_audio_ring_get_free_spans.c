/* movie_audio_ring_get_free_spans 0x156788: UNCHECKED (match_check.py: NO MATCH, 30 words differ, ours 43 words, original 40; same logic, but the original keeps the prefix fill and the hoisted ring size in the other registers and has no shared tail, ours adds 3 instructions of scheduling and register shuffle).
 * Where the next bytes of the movie audio go: before the ring is primed (state 0), the rest of the 40-byte prefix
 * and then the whole ring; afterwards the free space, as one span or, when it wraps, two (verified from the words;
 * the names are inferred). Results: pointer 1 and length 1, pointer 2 and length 2 (0 when unused). */
#include "movie_audio.h"

void movie_audio_ring_get_free_spans(MovieAudio *m, int *p1, int *n1, int *p2, int *n2)
{
    int fill, to_end, free_bytes;

    if (m->state == 0) {
        fill = m->prefix_fill;
        *n1 = 40 - fill;
        *p1 = (int)m + (fill + 4);
        *n2 = m->ring_size;
        *p2 = m->ring_data;
    } else {
        free_bytes = m->ring_size - m->bytes_written;
        to_end = m->ring_size - m->write_pos;
        if (!(to_end < free_bytes)) {
            *n1 = free_bytes;
            *p1 = m->ring_data + m->write_pos;
            *n2 = 0;
            *p2 = 0;
        } else {
            *n1 = to_end;
            *p1 = m->ring_data + m->write_pos;
            *p2 = m->ring_data;
            *n2 = free_bytes - (m->ring_size - m->write_pos);
        }
    }
}
