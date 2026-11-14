/* movie_run_playback: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/movie_run_playback.c had 4 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
int movie_run_playback(const char *name, int mode)
{
  MovieMpeg *mpeg;
  RingBuffer *ring;
  MovieFile *file;
  MovieMpeg *new_var;
  movie_threads_start(name);
  do
  {
    new_var = &movie_mpeg_state;
    file = &movie_file;
    mpeg = &movie_mpeg_state;
    ring = movie_ring;
    movie_player_loop(mpeg, ring, file);
    movie_threads_shutdown();
  }
  while (0);
  return movie_result;
  do
  {
  }
  while (0);
}
