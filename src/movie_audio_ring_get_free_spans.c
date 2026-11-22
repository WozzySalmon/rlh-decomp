/* movie_audio_ring_get_free_spans 0x156788: byte for byte the original's (match_check.py: MATCH, 2026-11-21).
 * Where the next bytes of the movie audio go: before the ring is primed (state 0), the rest of the 40-byte prefix
 * and then the whole ring; afterwards the free space, as one span or, when it wraps, two (verified from the words;
 * the names are inferred). Results: pointer 1 and length 1, pointer 2 and length 2 (0 when unused). */
#include "movie_audio.h"

void movie_audio_ring_get_free_spans(MovieAudio *m, int *p1, int *n1, int *p2, int *n2)
{
    if (m->state == 0) {
        int rd;

        /* nudge: pointer-typed store on n1 avoids int aliasing with m->prefix_fill
         * so prefix_fill stays in a0 and m moves to t1. */
        *(void **)n1 = (void *)(40 - m->prefix_fill);
        *p1 = (int)&m->prefix[m->prefix_fill];
        rd = m->ring_data;
        *n2 = m->ring_size;
        *p2 = rd;
    } else {
        int avail = m->ring_size - m->bytes_written;
        int write_pos = m->write_pos;
        int to_end = m->ring_size - write_pos;

        if (avail <= to_end) {
            int ring = m->ring_data;
            int pp = ring + write_pos;

            *n1 = avail;
            /* nudge: pointer-typed store on n2 lets ring + write_pos schedule before *n2 = 0. */
            *(void **)n2 = 0;
            *p1 = pp;
            *p2 = 0;
        } else {
            int ring = m->ring_data;
            int w, n;

            *n1 = to_end;
            *p1 = ring + write_pos;
            w = m->write_pos;
            n = avail - (m->ring_size - w);
            *p2 = m->ring_data;
            *n2 = n;
        }
    }
}
