/* movie_run_playback 0x158d08: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 18 words, original 18; the file ring's `lui`/`lw` pair is scheduled first, before the two addresses; the original has it last).
 * Starts the movie threads on the file `name` (a0 passes straight through), runs the player loop on the MPEG state
 * with the file ring and the file record, shuts the threads down and returns the player's result word
 * (verified: disassembly; mode is passed by movie_play and unused). Trial: research/matching-trial. */
#include "movie.h"

int movie_run_playback(const char *name, int mode)
{
    MovieMpeg *mpeg;
    RingBuffer *ring;
    MovieFile *file;

    movie_threads_start(name);
    file = &movie_file;
    mpeg = &movie_mpeg_state;
    ring = movie_ring;
    movie_player_loop(mpeg, ring, file);
    movie_threads_shutdown();
    return movie_result;
}
