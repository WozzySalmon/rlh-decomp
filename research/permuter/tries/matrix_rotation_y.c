/* matrix_rotation_y: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/matrix_rotation_y.c has 15.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
long matrix_rotation_y(RwMatrix *m, int angle)
{
  float c = cos_table[angle & 0x7ff];
  float *f = (float *) m;
  float s = sin_table[angle & 0x7ff];
  f[4] = 0.0f;
  f[0] = c;
  f[8] = s;
  f[1] = 0.0f;
  f[5] = 1.0f;
  f[9] = 0.0f;
  f[6] = 0.0f;
  f[2] = -s;
  f[10] = c;
  f[11] = f[4];
  f[7] = f[4];
  f[3] = f[4];
  s = 1.0f;
  f[15] = s;
}
