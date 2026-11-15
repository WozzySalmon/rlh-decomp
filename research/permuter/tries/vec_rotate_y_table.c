/* vec_rotate_y_table: decomp-permuter's try (2026-11-15): 45 words differ from the original's, where src/vec_rotate_y_table.c has 48.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void vec_rotate_y_table(RwV3d *v, float angle)
{
  float zero = 0.0f;
  int index = ((int) ((angle * 2048.0f) / 6.2831855f)) & 0x7ff;
  float s = sin_table[index];
  float *new_var3;
  float c = cos_table[index];
  float new_var4[2];
  float new_var5[2];
  float new_var2;
  float z = v->z;
  new_var4[0] = -new_var5[0];
  ;
  new_var5[1] = c * new_var5[0];
  new_var3 = &c;
  v->z = (c * z) + (s * new_var4[0]);
  new_var4[1] = new_var5[1];
  v->x = (s * z) + new_var4[1];
  new_var5[0] = v->x;
  new_var2 = ((*new_var3) * zero) + (s * zero);
  v->y = new_var2;
}
