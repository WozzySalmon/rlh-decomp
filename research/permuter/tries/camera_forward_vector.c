/* camera_forward_vector: decomp-permuter's try (2026-11-16): 8 words differ from the original's, where src/camera_forward_vector.c has 16.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
RwV3d *camera_forward_vector(RwV3d *out, Camera *camera)
{
  float new_var4[2];
  int new_var6;
  float *new_var2;
  float new_var;
  Camera *new_var5;
  RwV3d *new_var3;
  new_var4[1] = -camera->view[1][2];
  new_var4[0] = new_var5->view[2][2];
  new_var2 = new_var4;
  new_var = (out->x = -new_var5->view[0][2]);
  new_var6 = 0;
  new_var3->y = new_var4[1];
  new_var5 = camera;
  new_var4[new_var6] = new_var4[new_var6];
  new_var4[1] = new_var2[new_var6];
  new_var3 = out;
  new_var3->y = new_var4[1];
  out->z = -new_var2[1];
  return new_var3;
}
