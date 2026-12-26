/* movie_mpeg_restart_dma_callback 0x163df8: The MPEG library's restart-DMA callback: ipu_restore_dma_state on the ring
 * at 0x2dbf08; returns 1 (verified). */
#include "movie.h"
#include "ipu.h"

int movie_mpeg_restart_dma_callback(void)
{
    ipu_restore_dma_state((IpuRing *)mpeg_timestamp_queue);
    return 1;
}
