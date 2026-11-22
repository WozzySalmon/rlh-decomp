/* weapon_eject_shell: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/weapon_eject_shell.c has 3.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void weapon_eject_shell(Weapon *weapon)
{
  Actor *actor = &weapon->actor;
  ShellData *data = (ShellData *) (((char *) actor) + 0x168);
  ShellFrame L;
  void *frame;
  Actor *shell;
  RwV3d *v;
  float angle;
  float fx;
  RwV3d *pos;
  int model;
  frame = 0;
  if (((int) data->mode_flags) < 0)
  {
    frame = anim_find_frame_by_id(actor->anim, 9);
  }
  if (!frame)
  {
    frame = anim_find_frame_by_id(actor->anim, 3);
    if (!frame)
    {
      return;
    }
  }
  frame_world_position(frame, &L.pos);
  if (actor->attach)
  {
    v = &((RwMatrix *) path_point_position(actor->attach))->at;
    fx = v->x;
  }
  else
  {
    v = &actor->forward;
    fx = v->x;
  }
  L.forward.x = fx;
  L.forward.y = v->y;
  L.forward.z = v->z;
  if (actor->attach)
  {
    v = (RwV3d *) path_point_position(actor->attach);
    v3neg_copy(&L.neg_right, v);
  }
  else
  {
    v = &actor->right;
    v3neg_copy(&L.neg_right, v);
  }
  memset(&L.t, 0, 52);
  L.t.velocity_x = ((L.neg_right.x + rand_float_range(-0.5f, 0.5f)) * 0.5f) * 0.03333333507180214f;
  L.t.velocity_y = (fx = (L.neg_right.y + rand_float_range(1.5f, 2.5f)) * 0.03333333507180214f);
  L.t.velocity_z = ((L.neg_right.z + rand_float_range(-0.5f, 0.5f)) * 0.5f) * 0.03333333507180214f;
  L.t.word8 = 0;
  L.t.spin = rand_float_range(-15.0f, 15.0f);
  v3copy(&L.probe, &L.pos);
  L.t.floor_height = collision_floor_height_below(&L.probe, 0, 10.0f);
  L.t.word11 = -1;
  L.t.word1 = -1;
  if (((int) data->mode_flags) >= 0)
  {
    if (data->mode_flags & 0x20)
    {
      if (data->shell_kind == 0x71)
      {
        model = 0x77;
        angle = 0.0f;
      }
      else
      {
        angle = 90.0f;
        model = 0x75;
      }
    }
    else
      if (data->kind == 0x124)
    {
      model = 0x76;
      angle = 0.0f;
    }
    else
    {
      angle = 90.0f;
      model = 0x75;
    }
  }
  else
    if (data->mode_flags & 0x40)
  {
    model = (data->shell_kind_alt == 0x71) ? (0x77) : (0x75);
  }
  else
  {
    model = (data->kind == 0x124) ? (0x76) : (0x75);
  }
  if (model == 0x75)
  {
    L.t.model_id = 527;
  }
  else
  {
    L.t.model_id = 531;
  }
  shell = actor_create(0x1b, 0, &L.pos, (actor->attach) ? ((RwMatrix *) path_point_position(actor->attach)) : ((RwMatrix *) (&actor->right)), &L.t, 0, 0);
  actor_change_model(shell, model);
  actor_spin_x(shell, (int) ((angle * 2048.0f) / 360.0f));
  shell->flags |= 0x2000000;
  pos = &shell->pos;
  pos->x = L.pos.x;
  pos->y = L.pos.y;
  pos->z = L.pos.z;
}
