/* ipu_frames_pending 0x1639e8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * True when the bitstream ring is empty and Sony's library reports no pending frame (verified: disassembly). */
#include "movie.h"

int ipu_frames_pending(MovieMpeg *mpeg)
{
    int pending = 0;
    if (movie_stream_ring_get_fill_bytes(mpeg) == 0)
        pending = mpeg_has_no_pending_frame(mpeg) != 0;
    return pending;
}
