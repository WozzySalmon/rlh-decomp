/* camera_position: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/camera_position.c had 7 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
RwV3d *camera_position(RwV3d *out, Camera *camera)
{
  RwV3d *new_var;
  new_var = &camera->target;
  out->x = (*new_var).x;
  out->y = (*new_var).y;
  out->z = (*new_var).z;
  return out;
}
