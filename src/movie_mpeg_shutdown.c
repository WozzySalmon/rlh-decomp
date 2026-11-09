/* movie_mpeg_shutdown 0x163830: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Shuts down the bitstream ring, calls Sony's stub, frees the subtitle packet buffer if there is one; returns 1
 * (verified: disassembly). */
#include "movie.h"
#include "ipu.h"
#include "save.h"

int movie_mpeg_shutdown(MovieMpeg *mpeg)
{
    ipu_ring_shutdown((IpuRing *)((char *)mpeg + 0x48));
    mpeg_stub_return_true(mpeg);
    if (movie_subtitle_packet) {
        mem_free_tracked(movie_subtitle_packet);
        movie_subtitle_packet = 0;
    }
    return 1;
}
