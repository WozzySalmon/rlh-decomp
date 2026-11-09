/* movie_run_playback 0x158d08: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 18 words, original 18; argument set-up before the call to movie_player_loop is scheduled differently (the original loads the file ring last)).
 * Starts the movie threads on the file `name` (a0 passes straight through), runs the player loop on the MPEG state
 * with the file ring and the file record, shuts the threads down and returns the player's result word
 * (verified: disassembly; mode is passed by movie_play and unused). Trial: research/matching-trial. */
#include "movie.h"

int movie_run_playback(const char *name, int mode)
{
    movie_threads_start(name);
    movie_player_loop(&movie_mpeg_state, movie_ring, &movie_file);
    movie_threads_shutdown();
    return movie_result;
}
