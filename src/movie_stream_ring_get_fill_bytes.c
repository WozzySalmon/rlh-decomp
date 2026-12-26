/* movie_stream_ring_get_fill_bytes 0x1638f0: Returns ipu_ring_get_fill_bytes of the bitstream ring,
 * MovieMpeg.stream_ring at +0x48 (verified). */
#include "movie.h"
#include "ipu.h"

int movie_stream_ring_get_fill_bytes(MovieMpeg *mpeg)
{
    return ipu_ring_get_fill_bytes(&mpeg->stream_ring);
}
