/* camera_eye_position: decomp-permuter's try (2026-11-15): 4 words differ from the original's, where src/camera_eye_position.c has 8.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void camera_eye_position(RwV3d *out, void *camera_in)
{
  RwV3d *new_var3;
  float new_var;
  Camera *new_var4;
  Camera *new_var2;
  Camera *camera = camera_in;
  new_var4 = new_var2;
  if (new_var4)
  {
    out->x = (new_var = camera->eye.x);
    new_var2 = camera;
    new_var3 = out;
    new_var3->y = new_var2->eye.y;
    out->z = new_var2->eye.z;
  }
  else
  {
    out->x = (new_var = camera->eye.x);
    new_var2 = camera;
    camera = new_var2;
    new_var3 = out;
    new_var3->y = camera->eye.y;
    new_var3->z = camera->eye.z;
  }
}
