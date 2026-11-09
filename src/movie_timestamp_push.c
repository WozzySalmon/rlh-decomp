/* movie_timestamp_push 0x1638b0: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Builds an IpuStamp on the stack (first, second, position minus the ring's buffer start, length) and pushes it on the
 * timestamp queue at 0x2dbf08 (verified: disassembly; roles inferred). */
#include "movie.h"
#include "ipu.h"

void movie_timestamp_push(MovieMpeg *mpeg, long long first, long long second, int position, int length)
{
    IpuStamp stamp;
    stamp.first = first;
    stamp.second = second;
    stamp.field_10 = position - (int)((IpuRing *)((char *)mpeg + 0x48))->buffer;
    stamp.field_14 = length;
    mpeg_timestamp_queue_push((IpuRing *)mpeg_timestamp_queue, &stamp);
}
