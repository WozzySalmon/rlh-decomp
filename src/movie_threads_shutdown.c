/* movie_threads_shutdown 0x159270: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Ends the movie's threads and handlers (verified: disassembly): the two shutdown hooks (both are empty functions that
 * the original calls with an argument: the file ring and the frame queue), terminates and deletes the decode thread
 * and the idle thread, removes the DMAC and INTC handlers (channel/cause 2), shuts the MPEG decoder down, frees the
 * soundtrack stream and closes the movie file (a tail call). The two thread ids are this file's gp-relative words. */
#include "movie.h"
#include "movie_queue.h"
#include "ring_buffer.h"
#include "movie_audio.h"
#include "engine_init.h"

OWN(0x40fa18, int movie_decode_thread);
OWN(0x40fa1c, int movie_idle_thread);

void movie_threads_shutdown(void)
{
    ((void (*)(RingBuffer *))movie_shutdown_hook)(movie_ring);
    ((void (*)(MovieFrameQueue *))movie_shutdown_hook_noop)(&movie_frame_queue);
    TerminateThread(movie_decode_thread);
    DeleteThread(movie_decode_thread);
    TerminateThread(movie_idle_thread);
    DeleteThread(movie_idle_thread);
    DisableDmac(2);
    RemoveDmacHandler(2, movie_mpeg_state.dmac_handler_id);
    DisableIntc(2);
    RemoveIntcHandler(2, movie_mpeg_state.intc_handler_id);
    movie_mpeg_shutdown(&movie_mpeg_state);
    stream_thread_free(&movie_audio_stream);
    movie_close_file(&movie_file);
}
