/* camera_init: decomp-permuter's try (2026-11-22): 5 words differ from the original's, where src/camera_init.c has 10.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void camera_init(Actor *actor)
{
  CameraWords *w = &((CameraActor *) actor)->words;
  RwV3d a;
  RwV3d dir __attribute__((aligned(16)));
  RwV3d *forward;
  float length;
  float ax;
  if (actor->flags & 2)
  {
    void *attach = *((void **) (((char *) actor) + 0xa4));
    w->start_pos.x = ((attach) ? (actor_target_position(attach)) : (&actor->pos))->x;
    w->start_pos.y = ((*((void **) (((char *) actor) + 0xa4))) ? (actor_target_position(*((void **) (((char *) actor) + 0xa4)))) : (&actor->pos))->y;
    w->start_pos.z = ((*((void **) (((char *) actor) + 0xa4))) ? (actor_target_position(*((void **) (((char *) actor) + 0xa4)))) : (&actor->pos))->z;
    if (*((void **) (((char *) actor) + 0xa4)))
    {
      forward = &path_point_position(*((void **) (((char *) actor) + 0xa4)))->at;
      a.x = (ax = forward->x);
      a.y = forward->y;
    }
    else
    {
      forward = &actor->forward;
      ax = (a.x = forward->x);
      a.y = forward->y;
    }
    a.z = forward->z;
    {
      RwV3d *d;
      d = &dir;
      copy_v3(d, &a);
      length = vu0_aligned_length(d);
    }
    w->spline_angle = asinf(a.y / length) * 57.295776f;
    if (w->state != 2)
    {
      w->state = 0;
    }
    if (w->class_id == 0x44)
    {
      w->state = 1;
    }
    if (w->state == 1)
    {
      camera_setup((CameraActor *) actor);
    }
    w->word44 = w->forced_section;
  }
  scene_camera_current = 0;
  camera_blend_finish = 1;
  scene_camera_release = 0;
}
