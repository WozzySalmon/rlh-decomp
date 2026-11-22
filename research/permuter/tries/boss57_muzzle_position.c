/* boss57_muzzle_position: decomp-permuter's try (2026-11-22): 4 words differ from the original's, where src/boss57_muzzle_position.c has 11.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int boss57_muzzle_position(Creature *creature, int alt, RwV3d *out)
{
  RwV3d *o;
  int type;
  void *frame;
  RwV3d *p;
  Actor **new_var;
  unsigned int new_var2;
  o = out;
  if (!creature->anim)
  {
    p = (creature->attach) ? (actor_target_position(creature->attach)) : (&creature->pos);
  }
  else
  {
    type = creature->type;
    if ((type == 31) || ((type == 28) && (((Actor *) creature)->model == 92)))
    {
      char *record = ((char *) creature) + 0x168;
      if (((!alt) && (*((Actor **) (record + 0x74)))) && actor_is_weapon(*((Actor **) (record + 0x74))))
      {
        new_var = &(*((Actor **) (record + 0x74)));
        new_var2 = 0;
        actor_send_message(*new_var, (Actor *) creature, 0x7e, (int) o, new_var2);
        return 1;
      }
      p = (creature->attach) ? (actor_target_position(creature->attach)) : (&creature->pos);
    }
    else
    {
      if (type == 26)
      {
        frame = anim_find_frame_by_id(creature->anim, 3000);
        if (!frame)
        {
          frame = anim_find_frame_by_id(creature->anim, 1001);
        }
      }
      else
        if (alt)
      {
        frame = anim_find_frame_by_id(creature->anim, 3001);
      }
      else
      {
        frame = anim_find_frame_by_id(creature->anim, 3002);
      }
      if (frame)
      {
        frame_world_position(frame, o);
        return 1;
      }
      p = (creature->attach) ? (actor_target_position(creature->attach)) : (&creature->pos);
    }
  }
  o->x = p->x;
  o->y = p->y;
  o->z = p->z;
  return new_var2;
}
