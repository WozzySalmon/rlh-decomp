/* movie_stream_ring_commit_bytes 0x163820: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Tail-calls ipu_ring_commit_bytes on the bitstream ring at MovieMpeg + 0x48 (verified). */
#include "movie.h"
#include "ipu.h"

void movie_stream_ring_commit_bytes(MovieMpeg *mpeg, int bytes)
{
    ipu_ring_commit_bytes((IpuRing *)((char *)mpeg + 0x48), bytes);
}
