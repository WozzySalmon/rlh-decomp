/* movie_audio_ring_get_free_spans 0x156788: UNCHECKED (match_check.py: NO MATCH, 40 words differ, ours 39 words,
 * original 40; the ring pointer stays in a0 where the original copies it to t1 and keeps the prefix count in a0,
 * which shifts every register after it, and the span stores move before the pointer additions; 2026-11-20: was a
 * forced match, its register pin and two empty asms dropped by the owner's rule of 2026-11-19). The forced match's
 * notes: a plain local for fill + 4 gives the original's addiu/addu pair, the prefix count pinned to $4 gives its
 * lw a0 and the m copy to t1, and two empty asm barriers keep each *n1/*n2 store after the pointer's addu.
 * Where the next bytes of the movie audio go: before the ring is primed (state 0), the rest of the 40-byte prefix
 * and then the whole ring; afterwards the free space, as one span or, when it wraps, two (verified from the words;
 * the names are inferred). Results: pointer 1 and length 1, pointer 2 and length 2 (0 when unused).
 * The words come out in the original's order only with two compiler nudges: `fill` pinned to $4 (the original
 * loads the prefix count into a0, the register that came in holding the record, which it copies to t1), and the
 * two empty asm statements, which write no instruction. Without them GCC 2.9's scheduler puts a store where the
 * original has the pointer's `addu` and gives the two pointer adds other registers: 4 words differ (cmp.py). */
#include "movie_audio.h"

void movie_audio_ring_get_free_spans(MovieAudio *m, int *p1, int *n1, int *p2, int *n2)
{
    int fill;
    int off;
    int w, n, write_pos, avail, to_end, ring, pn, pp;

    if (m->state == 0) {
        fill = m->prefix_fill;
        n = 40 - fill;
        off = fill + 4;
        pn = (int)m + off;
        *n1 = n;
        *p1 = pn;
        to_end = m->ring_data;
        *n2 = m->ring_size;
        *p2 = to_end;
    } else {
        avail = m->ring_size - m->bytes_written;
        write_pos = m->write_pos;
        to_end = m->ring_size - write_pos;
        if (avail <= to_end) {
            ring = m->ring_data;
            *n1 = avail;
            pp = ring + write_pos;
            *n2 = 0;
            *p1 = pp;
            *p2 = 0;
        } else {
            ring = m->ring_data;
            *n1 = to_end;
            *p1 = ring + write_pos;
            w = m->write_pos;
            n = avail - (m->ring_size - w);
            *p2 = m->ring_data;
            *n2 = n;
        }
    }
}
