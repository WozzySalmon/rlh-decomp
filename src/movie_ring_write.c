/* movie_ring_write 0x1cf900: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * An MPEG put function (inferred; the first argument is unused): copies the chunk's bytes into the movie
 * soundtrack's stream record (movie_audio_stream) through its free spans and commits them, returning true if any
 * were written. The chunk's data pointer (+8, an address inside the ring, plus 4) is wrapped back into the ring if
 * it passed the end; the first part is the bytes up to the ring's end, the second the rest from the ring's start;
 * both lengths are the chunk's size less 4 (verified from the words; the meaning of the 4-byte skip is open). */
#include "ring_buffer.h"

int movie_ring_write(void *mpeg, MovieChunk *chunk, RingBuffer *ring)
{
    int p1, n1, p2, n2;
    int size = chunk->size - 4;
    unsigned int src = (unsigned int)chunk->data + 4;
    int first;
    int second;
    int copied;

    if (!((unsigned int)ring + ring->size > src))
        src -= ring->size;
    first = (unsigned int)ring + ring->size - src;
    if (size < first)
        first = size;
    second = size - first;
    movie_audio_ring_get_free_spans(&movie_audio_stream, &p1, &n1, &p2, &n2);
    copied = ring_buffer_copy_wrapped(p1, n1, p2, n2, (char *)src, first, (char *)ring, second);
    movie_audio_ring_commit_write(&movie_audio_stream, copied);
    return copied > 0;
}
