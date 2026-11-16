/* movie_mpeg_init 0x1636e8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Creates the MPEG decoder in `buffer`, registers the five callbacks (error, no data, stop DMA, restart DMA,
 * timestamp), clears the state word, sets up the bitstream ring (stream_ring, +0x48) from the last four arguments
 * and notes the movie clock (verified: disassembly; roles of a4 to a7 are ipu_ring_init's tags, sector count,
 * stamps, stamp count). */
#include "movie.h"
#include "movie_timer.h"
#include "ipu.h"

int movie_mpeg_init(MovieMpeg *mpeg, void *buffer, int buffer_size, void *bitstream, int a4, int a5, int a6, int a7)
{
    sceMpegCreate(mpeg, buffer, buffer_size);
    sceMpegAddCallback(mpeg, 0, movie_mpeg_error_callback, 0);
    sceMpegAddCallback(mpeg, 1, movie_mpeg_nodata_callback, 0);
    sceMpegAddCallback(mpeg, 2, movie_mpeg_stop_dma_callback, 0);
    sceMpegAddCallback(mpeg, 3, movie_mpeg_restart_dma_callback, 0);
    sceMpegAddCallback(mpeg, 5, movie_mpeg_timestamp_callback, 0);
    movie_state_clear(mpeg);
    ipu_ring_init(&mpeg->stream_ring, bitstream, a4, a5, (IpuStamp *)a6, a7);
    movie_clock_last = movie_timer_update();
    return 1;
}
