/* movie_threads_start 0x159000: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 156 words, original 156;
 * the two address builds before the call are interleaved where the original keeps the entry's lui/addiu pair
 * together ahead of the other pair, and two stack stores move; 2026-11-20: was a forced match, its empty asm
 * dropped by the owner's rule of 2026-11-19). The forced match's notes: the idle entry address is split into a
 * local with an identity asm ("=r"(entry) : "0"(entry)) between the address build and the param.entry store.
 * Starts the movie playback of the file `name` (verified: disassembly): clears the vsync handler's words, enables the
 * DMAC and clears its channel 2 flag, initialises the file ring, the MPEG library and decoder state (with the buffers
 * movie_alloc_buffers made), the soundtrack stream and the video decoder (and the audio one when the movie has a
 * soundtrack), the frame queue (its images through the uncached alias, 0x20000000), then creates and starts the idle
 * thread and the decode thread (priority 1, the game's gp), opens the file (retrying until it works) and installs
 * the vsync INTC and the DMAC handlers for channel/cause 2. */
#include "movie.h"
#include "engine_init.h"
#include "ring_buffer.h"
#include "movie_audio.h"
#include "movie_queue.h"

OWN(0x40f9ec, int movie_has_audio);
OWN(0x40fa18, int movie_decode_thread);
OWN(0x40fa1c, int movie_idle_thread);

void movie_threads_start(const char *name)
{
    ThreadParam param;
    int thread;
    void *entry;

    movie_vsync_enabled = 0;
    movie_vsync_count = 0;
    movie_frame_release_pending = 0;
    movie_vsync_word_d4 = 0;
    movie_vsync_word_d8 = 0;
    DMAC_CTRL |= 3;
    DMAC_STAT = 4;
    ring_buffer_init(movie_ring);
    sceMpegInit();
    movie_mpeg_init(&movie_mpeg_state, movie_mpeg_buffer, 0x13c768, movie_bitstream_buffer, movie_mpeg_work, 256,
                    movie_mpeg_work2, 512);
    stream_thread_init(&movie_audio_stream, movie_audio_ring_data, 0xc000, 24576);
    movie_mpeg_create_decoder(&movie_mpeg_state, 0, 0, movie_video_put, movie_ring);
    if (movie_has_audio)
        movie_mpeg_create_decoder(&movie_mpeg_state, 2, 0, movie_ring_write, movie_ring);
    movie_frame_queue_init(&movie_frame_queue, (char *)((movie_frame_images & 0x0fffffff) | 0x20000000),
                           (MovieFrameRecord *)movie_frame_records, 2);
    param.stack = (void *)movie_idle_stack;
    entry = movie_idle_thread_entry;
    param.entry = entry;
    param.stack_size = 2048;
    param.init_priority = 1;
    param.gp = game_gp;
    param.option = 0;
    thread = CreateThread(&param);
    movie_idle_thread = thread;
    _StartThread(thread, 0);
    param.entry = movie_decode_thread_entry;
    param.stack = (void *)movie_decode_stack;
    param.stack_size = 16384;
    param.init_priority = 1;
    param.gp = game_gp;
    param.option = 0;
    thread = CreateThread(&param);
    movie_decode_thread = thread;
    _StartThread(thread, &movie_mpeg_state);
    while (movie_open_file(&movie_file, name) == 0)
        ;
    movie_mpeg_state.intc_handler_id = AddIntcHandler(2, (int (*)(int))movie_vsync_handler, 0);
    EnableIntc(2);
    movie_mpeg_state.dmac_handler_id = AddDmacHandler(2, (int (*)(int))movie_vblank_end_handler, 0);
    EnableDmac(2);
}
