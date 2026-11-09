/* movie_decode_thread_entry 0x163a30: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * The decode thread: resets the bitstream ring and the frame queue, runs movie_decode_loop, then waits until the queue is
 * empty and sets the state word to 3 (decode finished) (verified: disassembly). */
#include "movie.h"
#include "ipu.h"

void movie_decode_thread_entry(MovieMpeg *mpeg)
{
    ipu_ring_reset((IpuRing *)((char *)mpeg + 0x48));
    movie_frame_queue_reset(&movie_frame_queue);
    movie_decode_loop(mpeg);
    while (movie_frame_queue.count != 0)
        ;
    movie_state_exchange(mpeg, 3);
}
