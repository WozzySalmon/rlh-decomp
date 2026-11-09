/* movie_stream_ring_get_write_spans 0x163818: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Tail-calls ipu_ring_get_write_spans on the bitstream ring embedded at MovieMpeg + 0x48 (verified). */
#include "movie.h"
#include "ipu.h"

void movie_stream_ring_get_write_spans(MovieMpeg *mpeg, char **ptr1, int *len1, char **ptr2, int *len2)
{
    ipu_ring_get_write_spans((IpuRing *)((char *)mpeg + 0x48), ptr1, len1, ptr2, len2);
}
