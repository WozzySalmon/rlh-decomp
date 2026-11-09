/* movie_stream_ring_get_fill_bytes 0x1638f0: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Returns ipu_ring_get_fill_bytes of the bitstream ring at MovieMpeg + 0x48 (verified). */
#include "movie.h"
#include "ipu.h"

int movie_stream_ring_get_fill_bytes(MovieMpeg *mpeg)
{
    return ipu_ring_get_fill_bytes((IpuRing *)((char *)mpeg + 0x48));
}
