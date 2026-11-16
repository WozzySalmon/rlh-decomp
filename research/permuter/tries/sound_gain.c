/* sound_gain: decomp-permuter's try (2026-11-16): 7 words differ from the original's, where src/sound_gain.c has 8.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
float sound_gain(int db, int column)
{
  int new_var2;
  float *new_var;
  int new_var3;
  new_var2 = db;
  new_var3 = new_var2 + 40;
  new_var = &sound_gain_table[new_var3][column];
  return *new_var;
}
