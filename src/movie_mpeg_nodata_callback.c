/* movie_mpeg_nodata_callback 0x163da0: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * The MPEG library's no-data callback: yields the thread, refills the bitstream ring (the timestamp queue's ring at
 * 0x2dbf08), returns 1 (verified). */
#include "movie.h"
#include "ipu.h"

int movie_mpeg_nodata_callback(void)
{
    thread_yield();
    ipu_ring_refill_after_nodata((IpuRing *)mpeg_timestamp_queue);
    return 1;
}
