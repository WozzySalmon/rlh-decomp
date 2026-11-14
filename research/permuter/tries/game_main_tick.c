/* game_main_tick: decomp-permuter's try (2026-11-14): 5 words differ from the original's, where src/game_main_tick.c has 23.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int game_main_tick(void)
{
  if ((sound_get_error_class() != 1) & (((unsigned) (game_sub_mode + 1)) < 2))
  {
    screen_push_enter(0x40, 1);
  }
  level_change();
  if ((!cutscene_voice_blocked) || ((level_update_counter & 7) == 0))
  {
    frame_draw_world();
  }
  if (screenshot_requested)
  {
    frame_draw_world();
    frame_draw_world();
    frame_draw_world();
    screenshot_requested = 0;
    screenshot_capture_and_save();
  }
  if (pad_check_hold)
  {
    movie_play(movie_names[pad_check_hold], 1);
    pad_check_hold = 0;
  }
  return 1;
}
