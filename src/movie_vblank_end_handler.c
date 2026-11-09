/* movie_vblank_end_handler 0x157938: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * an INTC handler (returns 0). When the vsync handler has left its release
 * word set (movie_frame_release_pending, this file's own), it pops the displayed frame off the frame queue and
 * clears the word; then `sync` and `ei` (verified: disassembly; the roles are inferred). */
#include "movie.h"
#include "movie_queue.h"

OWN(0x40f9d0, volatile int movie_frame_release_pending);

int movie_vblank_end_handler(void)
{
    if (movie_frame_release_pending) {
        movie_frame_queue_pop(&movie_frame_queue);
        movie_frame_release_pending = 0;
    }
    __asm__ volatile("sync\n\tei");
    return 0;
}
