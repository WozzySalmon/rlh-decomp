/* movie_mpeg_stop_dma_callback 0x163dd0: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * The MPEG library's stop-DMA callback: ipu_save_dma_state on the ring at 0x2dbf08; returns 1 (verified). */
#include "movie.h"
#include "ipu.h"

int movie_mpeg_stop_dma_callback(void)
{
    ipu_save_dma_state((IpuRing *)mpeg_timestamp_queue);
    return 1;
}
