/* bfg_eject_shell: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/bfg_eject_shell.c had 3 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void bfg_eject_shell(Actor *actor, int model, int bone)
{
  ShellFrame L;
  void *frame;
  Actor *shell;
  RwV3d *v;
  float turn;
  float angle;
  RwV3d *p;
  float x;
  frame = anim_find_frame_by_id(actor->anim, bone);
  if (frame == 0)
  {
    return;
  }
  frame_world_position(frame, &L.pos);
  memset(&L.t, 0, 52);
  if (actor->attach)
  {
    v = (RwV3d *) (((char *) path_point_position(actor->attach)) + 0x20);
    x = v->x;
  }
  else
  {
    v = &actor->forward;
    x = v->x;
  }
  L.forward.x = x;
  L.forward.y = v->y;
  L.forward.z = v->z;
  if (actor->attach)
  {
    v = path_point_position(actor->attach);
    v3neg_copy(&L.neg_right, v);
  }
  else
  {
    v = &actor->right;
    v3neg_copy(&L.neg_right, v);
  }
  x = ((L.neg_right.x + rand_float_range(-0.5f, 0.5f)) * 0.5f) * 0.03333333507180214f;
  angle = 0.0f;
  L.t.velocity_x = x;
  L.t.velocity_y = (L.neg_right.y + rand_float_range(1.5f, 2.5f)) * 0.03333333507180214f;
  L.t.velocity_z = ((L.neg_right.z + rand_float_range(-0.5f, 0.5f)) * 0.5f) * 0.03333333507180214f;
  L.t.word8 = angle;
  L.t.spin = rand_float_range(-15.0f, 15.0f);
  L.probe.x = L.pos.x;
  L.probe.y = L.pos.y;
  L.probe.z = L.pos.z;
  L.t.floor_height = collision_floor_height_below(&L.probe, 0, 10.0f);
  L.t.word11 = -1;
  L.t.word1 = -1;
  shell = actor_create(0x1b, 0, &L.pos, (actor->attach) ? ((void *) path_point_position(actor->attach)) : ((void *) (&actor->right)), &L.t, 0, 0);
  actor_change_model(shell, model);
  turn = (angle * 2048.0f) / 360.0f;
  actor_spin_x(shell, (int) turn);
  shell->flags |= 0x2000000;
  p = &shell->pos;
  shell->pos.x = L.pos.x;
  p->y = L.pos.y;
  p->z = L.pos.z;
}
