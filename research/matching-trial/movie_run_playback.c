/* movie_run_playback 0x158d08: matching trial (CLOSE 6-of-18 differ, 2026-11-08). Starts the movie threads, runs the
 * player loop with two stand-in buffers and a word, shuts the threads down, returns a status word. */
extern void movie_threads_start(void);
extern void movie_player_loop(void *state, int arg, void *aux);
extern void movie_threads_shutdown(void);
extern char movie_player_state[];   /* 0x2dbec0 */
extern char movie_player_aux[];     /* 0x2dbe88 */
extern int movie_play_arg;          /* 0x40fa14 */
extern int movie_play_result;       /* 0x40fa24 */

int movie_run_playback(void)
{
    movie_threads_start();
    movie_player_loop(movie_player_state, movie_play_arg, movie_player_aux);
    movie_threads_shutdown();
    return movie_play_result;
}
