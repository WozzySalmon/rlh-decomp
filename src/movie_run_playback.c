/* movie_run_playback 0x158d08: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the player
 * call sits in a one-pass do-while with the state's address copied to an unused local).
 * Starts the movie threads on the file `name` (a0 passes straight through), runs the player loop on the MPEG state
 * with the file ring and the file record, shuts the threads down and returns the player's result word
 * (verified: disassembly; mode is passed by movie_play and unused). Trial: research/matching-trial. */
#include "movie.h"

int movie_run_playback(const char *name, int mode)
{
    MovieMpeg *mpeg;
    RingBuffer *ring;
    MovieFile *file;
    MovieMpeg *state;

    movie_threads_start(name);
    /* nudge: a one-pass do-while holds the player call, and the state's address is also copied to a local that is
       not used again; the original's code has the file ring's load after the two addresses (found by the
       permuter) */
    do {
        state = &movie_mpeg_state;
        file = &movie_file;
        mpeg = &movie_mpeg_state;
        ring = movie_ring;
        movie_player_loop(mpeg, ring, file);
        movie_threads_shutdown();
    } while (0);
    return movie_result;
}
