/* movie_mpeg_create_decoder 0x1637f8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Registers an MPEG stream callback with Sony's library and returns 1 (verified: disassembly; the argument roles
 * follow the PS2 SDK's sceMpegAddStrCallback, inferred). */
#include "movie.h"

int movie_mpeg_create_decoder(MovieMpeg *mpeg, int type, int a2, int (*put)(void *, MovieChunk *, RingBuffer *), RingBuffer *ring)
{
    sceMpegAddStrCallback(mpeg, type, a2, put, ring);
    return 1;
}
