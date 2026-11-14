/* camera_eye_position: decomp-permuter's try (2026-11-14): 5 words differ from the original's, where src/camera_eye_position.c has 8.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void camera_eye_position(RwV3d *out, void *camera_in)
{
  float new_var;
  Camera *new_var2;
  Camera *camera = camera_in;
  if (new_var2)
  {
    out->x = (new_var = camera->eye.x);
    new_var2 = camera;
    out->y = new_var2->eye.y;
    out->z = new_var2->eye.z;
  }
  else
  {
    out->x = (new_var = camera->eye.x);
    new_var2 = camera;
    out->y = new_var2->eye.y;
    out->z = new_var2->eye.z;
  }
}
