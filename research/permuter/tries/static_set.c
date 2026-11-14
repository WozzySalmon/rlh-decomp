/* static_set: decomp-permuter's try (2026-11-13): 8 words differ from the original's, where src/static_set.c has 12.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void static_set(int id, float *a, float *b, int c, float f)
{
  screen_static.id = id;
 do { screen_static.corner_a[0] = a[0]; screen_static.corner_a[1] = a[1]; screen_static.corner_b[0] = b[0]; screen_static.corner_b[1] = b[1]; } while (0);
  screen_static.strength = f;
  screen_static.mode = c;
}
