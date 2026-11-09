/* movie_mpeg_restart_dma_callback 0x163df8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * The MPEG library's restart-DMA callback: ipu_restore_dma_state on the ring at 0x2dbf08; returns 1 (verified). */
#include "movie.h"
#include "ipu.h"

int movie_mpeg_restart_dma_callback(void)
{
    ipu_restore_dma_state((IpuRing *)mpeg_timestamp_queue);
    return 1;
}
