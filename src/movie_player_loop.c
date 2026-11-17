/* movie_player_loop 0x158d50: UNCHECKED (match_check.py: NO MATCH, 64 words differ, ours 153 words, original 155; the decoder state is read first here, a pure getter that only costs the one call the last pass saves: that split of the test block is what stops GCSE's PRE, and the original tests the byte count first in one block with the state call after it and no hoist; the entry's register set and the ring base follow from it, and ours is two words short).
 * with the C below, `-fno-gcse` gives the original's shape (the loop test in the branch delay slots), so gcse's PRE
 * is the one thing left; the only lever found so far is the block split above, from reading the state first.
 * The movie's feeding loop (verified: disassembly; roles inferred): reads pad 0 each pass and, when a button in the
 * allowed set (0xffff, or only 0x800 once the game state is nonzero) is newly pressed, asks the decoder to stop; fills
 * the file ring from the file in 64 KB reads; yields to the other threads (thread_yield) every pass, read or not
 * (verified: the branch past the read lands on the call; the C yielded only after a read until 2026-11-14); hands the stored bytes to sceMpegDemuxPss; pumps the soundtrack; and
 * when the frame queue is full and the soundtrack ring is full for the first time, waits for the GS field and starts
 * the soundtrack. Runs until the file's bytes are all demuxed or the decoder has finished (state 3), then waits for
 * the decoder to drain and clears the play flags and closes the soundtrack. Returns 1. */
#include "movie.h"
#include "screen.h"
#include "input.h"

OWN(0x40f9ec, int movie_has_audio);

int movie_player_loop(MovieMpeg *mpeg, RingBuffer *ring, MovieFile *file)
{
    unsigned char pad[32];
    char *span;
    char *read_span;
    int started;
    int previous;
    int mask;
    int to_read;
    int to_demux;
    int free_bytes;
    int stored;
    int n;
    int now;
    int pressed;

    mask = 0x800;
    if (game_state == 0)
        mask = 0xffff;
    started = 0;
    previous = 0;
    to_demux = file->size;
    to_read = to_demux;
    while (movie_state_get(mpeg) != 3 && to_demux >= 5) {
        if (scePadRead(0, 0, pad) > 0)
            movie_result = ((pad[2] << 8) | pad[3]) ^ 0xffff;
        else
            movie_result = 0;
        now = movie_result;
        pressed = (previous ^ now) & now & mask;
        previous = now;
        if (pressed) {
            if (mpeg->field_08 >= 11)
                movie_state_set_stop_requested(&movie_mpeg_state);
        }
        free_bytes = ring_buffer_write_span(ring, &span);
        if (to_read > 0 && free_bytes > 0xffff) {
            n = movie_read_data(file, span, 0x10000);
            to_read -= n;
            ring_buffer_commit(ring, n);
        }
        thread_yield();
        stored = ring_buffer_read_span(ring, &read_span);
        if (stored > 0) {
            n = sceMpegDemuxPss(mpeg, read_span, stored, ring->data, ring->size);
            to_demux -= n;
            ring_buffer_consume(ring, n);
        }
        movie_audio_pump_tick();
        if (started == 0 && movie_frame_queue_is_full(&movie_frame_queue) && movie_audio_buffer_ready()) {
            movie_wait_field_and_start(1);
            if (movie_has_audio)
                movie_audio_start_jump(&movie_audio_stream);
            started = 1;
        }
    }
    while (ipu_decode_remaining(mpeg) == 0)
        thread_yield();
    while (ipu_frames_pending(mpeg) == 0 && movie_state_get(mpeg) != 3)
        thread_yield();
    movie_clear_play_flags();
    if (movie_has_audio)
        movie_audio_close(&movie_audio_stream);
    return 1;
}
