/* ipu_decode_remaining 0x163918: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Feeds the four bytes of movie_end_code (inferred: an end-of-stream code) into the bitstream ring when there is room
 * for them: gets the ring's write spans, copies the code into them (through the uncached alias, address | 0x20000000),
 * commits the copied bytes, rounds the ring up to a sector, and moves the state word from 0 to 2. Returns 0 when the
 * spans hold fewer than 4 bytes, else 1 (verified: disassembly). */
#include "movie.h"
#include "ipu.h"

typedef struct EndCode { char bytes[4]; } EndCode;

int ipu_decode_remaining(MovieMpeg *mpeg)
{
    EndCode code;
    char *ptr1;
    int len1;
    char *ptr2;
    int len2;
    int copied;

    code = *(EndCode *)movie_end_code;
    movie_stream_ring_get_write_spans(mpeg, &ptr1, &len1, &ptr2, &len2);
    if (len1 + len2 < 4)
        return 0;
    copied = ring_copy_wrapped_spans((char *)((unsigned int)ptr1 & 0xfffffff | 0x20000000), len1,
                                     (char *)((unsigned int)ptr2 & 0xfffffff | 0x20000000), len2,
                                     code.bytes, 4, 0, 0);
    movie_stream_ring_commit_bytes(&movie_mpeg_state, copied);
    ipu_ring_round_up_2k((IpuRing *)((char *)mpeg + 0x48));
    if (mpeg->state == 0)
        mpeg->state = 2;
    return 1;
}
