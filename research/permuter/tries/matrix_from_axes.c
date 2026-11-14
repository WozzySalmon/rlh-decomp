/* matrix_from_axes: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/matrix_from_axes.c had 26 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void matrix_from_axes(RwMatrix *out, RwV3d *x_axis, RwV3d *y_axis, RwV3d *z_axis)
{
  float new_var;
  float *o = (float *) out;
  out->right.x = x_axis->x;
  out->up.x = y_axis->x;
  out->at.x = z_axis->x;
  out->right.y = x_axis->y;
  out->up.y = y_axis->y;
  out->at.y = z_axis->y;
  out->right.z = x_axis->z;
  out->up.z = y_axis->z;
  out->at.z = z_axis->z;
  new_var = 0.0f;
  o[15] = 1.0f;
  o[3] = 0.0f;
  o[11] = 0.0f;
 do { o[7] = new_var; } while (0);
}
