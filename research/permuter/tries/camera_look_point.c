/* camera_look_point: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/camera_look_point.c has 6.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void camera_look_point(Actor *viewer, Actor *target, int joint, RwV3d *out)
{
  RwV3d *from;
  RwV3d *to;
  float dist;
  float height;
  float h;
  float k;
  float rise;
  if (joint >= 1000)
  {
    actor_joint_world_position(target, joint, out);
    return;
  }
  if (target->class_flags & 0x87)
  {
    to = (target->attach) ? (actor_target_position(target->attach)) : (&target->pos);
    out->x = to->x;
    out->y = to->y;
    out->z = to->z;
    from = (viewer->attach) ? (actor_target_position(viewer->attach)) : (&viewer->pos);
    to = (target->attach) ? (actor_target_position(target->attach)) : (&target->pos);
    dist = vec3_distance_squared_xz(from, to);
    dist = (dist < 0.0f) ? (0.0f) : ((dist > 36.0f) ? (36.0f) : (dist));
    h = target->field_124 + target->field_124;
    if (!(h < 1.7f))
    {
      height = 1.7f;
    }
    else
    {
      height = h;
    }
  }
  else
  {
    actor_model_center(target, out);
    return;
  }
  k = 0.6f;
  h = (((height / 1.7f) * k) * dist) / 36.0f;
  rise = height - h;
  out->y = out->y + rise;
}
