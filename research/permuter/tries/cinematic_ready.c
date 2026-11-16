/* cinematic_ready: decomp-permuter's try (2026-11-16): 12 words differ from the original's, where src/cinematic_ready.c has 22.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int cinematic_ready(void)
{
  int r = 0;
  int new_var;
  if (((((cinematic_mode == 1) && (letterbox_amount == 0.5f)) && (fade_time_left == 0.0f)) && (fade_out == 0)) && (stick_frame_side == 0))
  {
    r = cinematic_mode;
    if (scene_mgr_current)
    {
      new_var = 0;
      ;
    }
  }
  return new_var;
}
