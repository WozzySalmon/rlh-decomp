/* matrix_identity: decomp-permuter's try (2026-11-14): 20 words differ from the original's, where src/matrix_identity.c has 21.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void matrix_identity(RwMatrix *m)
{
  float (*row)[4] = (float (*)[4]) m;
  int i;
  int j;
  for (i = 0; i < (i = 4); i++)
  {
    for (j = 0; j < i; j++)
    {
      row[i][j] = (i == j) ? (1.0f) : (0.0f);
    }

  }

}
