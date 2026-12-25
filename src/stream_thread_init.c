/* stream_thread_init 0x156568: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Clears a movie audio stream record, stores a1/a2/a3, allocates the IOP heap buffer (a3 bytes) and a 0x800-byte
 * control block, zeroes the control image and copies it to the IOP; returns 1 on success, 0 on failure (verified). */
#include "movie_audio.h"
#include "system.h"

int stream_thread_init(MovieAudio *m, int a1, int a2, int a3)
{
    m->state = 0;
    m->prefix_fill = 0;
    m->write_pos = 0;
    m->bytes_written = 0;
    m->bytes_total = 0;
    m->bytes_sent = 0;
    m->read_pos = 0;
    m->buffer_offset = 0;
    m->ring_data = a1;
    m->ring_size = a2;
    m->size = a3;
    m->buffer_base = sceSifAllocIopHeap(a3);
    if (m->buffer_base < 0)
        return 0;
    m->control_block = sceSifAllocIopHeap(0x800);
    if (m->control_block < 0)
        return 0;
    memset(movie_audio_control_image, 0, 0x800);
    sif_dma_copy_wait(m->control_block, movie_audio_control_image, 0x800);
    return 1;
}
