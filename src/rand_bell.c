/* rand_bell 0x1cf778: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the file declares
 * rand_bell_index OWN(0x41060c) so its read is one gp-relative load, the table value is loaded into a local before
 * the index advances, and the next index is a local that turns the select into slt/movn).
 * The next of the 4096 bell-shaped numbers in -1..1, starting at a random index the first time (the index is
 * negative until then) and wrapping around at 4096 (verified: the words). */
#include "rand.h"
#include "system.h"
#include "movie.h"

/* rand.h names it; the original reaches it gp-relative, so it is this file's own for the match build */
OWN(0x41060c, int rand_bell_index);

float rand_bell(void)
{
    int index = rand_bell_index;
    int next;
    int wrap;
    float value;

    if (index < 0) {
        index = rand() & 0xfff;
        rand_bell_index = index;
    }
    value = rand_bell_table[index];
    next = index + 1;
    wrap = next > -1 ? next : index + 0x1000;
    index = next - ((wrap >> 12) << 12);
    rand_bell_index = index;
    return value;
}

/* movie_video_put 0x1cf7f8 (no export entry: the export folds it into rand_bell's range, after seven dead words the
 * original has there, so match_check.py compares it at its own address). The MPEG put function for the video
 * stream (movie_threads_start hands it to movie_mpeg_create_decoder), movie_ring_write's twin: copies the chunk's
 * bytes (up to the ring's end, then the rest from its start) into the decoder's stream ring through its free spans,
 * written through their uncached addresses (0x20000000 | the low 28 bits); when any were copied, records the
 * chunk's two timestamps with where they went; commits them and returns true if any were written (verified from
 * the words; the first argument is unused). */
int movie_video_put(void *mpeg, MovieChunk *chunk, RingBuffer *ring)
{
    char *p1, *p2;
    int n1, n2;
    char *src = chunk->data;
    unsigned int size = chunk->size;
    unsigned int first = (unsigned int)ring + ring->size - (unsigned int)src;
    unsigned int second;
    int copied;

    if (size < first)
        first = size;
    second = size - first;
    movie_stream_ring_get_write_spans(&movie_mpeg_state, &p1, &n1, &p2, &n2);
    copied = ring_buffer_copy_wrapped((char *)(((unsigned int)p1 & 0x0fffffff) | 0x20000000), n1,
                                      (char *)(((unsigned int)p2 & 0x0fffffff) | 0x20000000), n2,
                                      src, first, (char *)ring, second);
    if (copied > 0)
        movie_timestamp_push(&movie_mpeg_state, chunk->pts, chunk->dts, (int)p1, copied);
    movie_stream_ring_commit_bytes(&movie_mpeg_state, copied);
    return copied > 0;
}
