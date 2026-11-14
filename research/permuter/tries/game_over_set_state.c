/* game_over_set_state: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/game_over_set_state.c has 5.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void game_over_set_state(int r, int g, int b, int frames, int alpha, int hold, int a6)
{
  int new_var3;
  int new_var;
  long new_var4;
  int new_var2;
  screen_tint.red = r;
  screen_tint.seventh = a6;
  screen_tint.green = g;
  screen_tint.blue = b;
  new_var3 = 0xff;
  new_var2 = frames;
  new_var4 = 0;
 do { screen_tint.frames = new_var2; { do { } while (new_var4); screen_tint.alpha_max = (new_var = alpha) & new_var3; screen_tint.hold = hold; } } while (new_var4);
  screen_tint.frames_left = frames;
}
