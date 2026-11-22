/* actor_point_in_facing_cone: decomp-permuter's try (2026-11-22): 5 words differ from the original's, where src/actor_point_in_facing_cone.c has 9.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int actor_point_in_facing_cone(float angle, Actor *viewer, RwV3d *point, int *behind)
{
  RwV3d direction;
  RwV3d fwd;
  RwV3d forward;
  RwV3d *f;
  RwV3d *vp;
  float dot;
  float cosv;
  float fx;
  float fy;
  float fz;
  if (angle >= 360.0f)
  {
    return 1;
  }
  vp = (viewer->attach) ? (actor_target_position(viewer->attach)) : (&viewer->pos);
  direction.x = point->x - vp->x;
  direction.y = vp->y;
  direction.y = point->y - direction.y;
  direction.z = point->z - vp->z;
  direction.y = 0.0f;
  vec3_normalize_unguarded(&direction);
  if (viewer->attach)
  {
    f = (RwV3d *) (((char *) path_point_position(viewer->attach)) + 0x20);
    fx = f->x;
  }
  else
  {
    f = &viewer->forward;
    fx = f->x;
  }
  forward.x = fx;
  forward.y = f->y;
  forward.z = f->z;
  fy = f->y;
  fx = f->x;
  fz = f->z;
  fwd.x = fx;
  fwd.y = fy;
  f = &forward;
  fwd.z = fz;
  if (behind)
  {
    *behind = 0;
  }
  dot = ((direction.x * fwd.x) + (direction.y * fwd.y)) + (direction.z * fwd.z);
  cosv = (dot < (-1.0f)) ? (-1.0f) : ((1.0f < dot) ? (1.0f) : (dot));
  if ((acosf(cosv) * 57.295776f) <= (angle * 0.5f))
  {
    return 1;
  }
  if ((0.0f <= cosv) && behind)
  {
    *behind = 1;
  }
  return 0;
}
