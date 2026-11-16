/* movie_stream_ring_commit_bytes 0x163820: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Tail-calls ipu_ring_commit_bytes on the bitstream ring, MovieMpeg.stream_ring at +0x48 (verified). */
#include "movie.h"
#include "ipu.h"

void movie_stream_ring_commit_bytes(MovieMpeg *mpeg, int bytes)
{
    ipu_ring_commit_bytes(&mpeg->stream_ring, bytes);
}
