/* stream_thread_free 0x156610: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Frees the two IOP heap buffers of a movie audio stream record; returns 1 (verified). */
#include "movie_audio.h"

int stream_thread_free(MovieAudio *m)
{
    sceSifFreeIopHeap(m->buffer_base);
    sceSifFreeIopHeap(m->control_block);
    return 1;
}
