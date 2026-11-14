/* camera_position: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/camera_position.c has 7.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
RwV3d *camera_position(RwV3d *out, Camera *camera)
{
  RwV3d *new_var;
  new_var = &camera->target;
  out->x = (*new_var).x;
  out->y = (*new_var).y;
  out->z = (*new_var).z;
  return out;
}
