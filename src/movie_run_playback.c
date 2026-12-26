/* movie_run_playback 0x158d08: Starts the movie threads on the file `name` (a0 passes straight through), runs the
 * player loop on the MPEG state with the file ring and the file record, shuts the threads down and returns the
 * player's result word (verified: disassembly; mode is passed by movie_play and unused).
 * Written this way to match: the player call sits in a one-pass do-while with the state's address copied to an unused
 * local. */
#include "movie.h"

int movie_run_playback(const char *name, int mode)
{
    MovieMpeg *mpeg;
    RingBuffer *ring;
    MovieFile *file;
    MovieMpeg *state;

    movie_threads_start(name);
    /* nudge: a one-pass do-while holds the player call, and the state's address is also copied to a local that is
       not used again; the original's code has the file ring's load after the two addresses */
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
