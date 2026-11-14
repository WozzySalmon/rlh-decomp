/* egg_spawner_update: decomp-permuter's try (2026-11-13): 42 words differ from the original's, where src/egg_spawner_update.c has 48.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void egg_spawner_update(Actor *spawner)
{
  Actor **new_var;
  char *d;
  Body *body;
  RwV3d start;
  RwV3d dest;
  RwV3d dir;
  struct 
  {
    RwV3d v;
    float pad;
  } aim __attribute__((aligned(16)));
  RwV3d *p;
  RwV3d *q;
  RwV3d *ap;
  if (spawner == egg_spawner_table[0].spawner)
  {
    egg_spawner_manager();
  }
  d = ((char *) spawner) + 0x168;
  switch ((unsigned int) (*((int *) (((char *) spawner) + 0x270))))
  {
    case 1:
      return;

    case 2:
      if (actor_clip_done(spawner))
    {
      *((int *) (((char *) spawner) + 0x270)) = 3;
    }
      return;

    case 3:
      new_var = (Actor **) (d + 0x24);
      if ((*((Actor **) (d + 0x24))) == 0)
    {
      return;
    }
      if ((*new_var)->attach)
    {
      p = actor_target_position((*((Actor **) (d + 0x24)))->attach);
    }
    else
    {
      p = &(*((Actor **) (d + 0x24)))->pos;
    }
      start.x = p->x;
      start.y = p->y;
      start.z = p->z;
      if (controlled_actor->attach)
    {
      q = actor_target_position(controlled_actor->attach);
    }
    else
    {
      q = &controlled_actor->pos;
    }
      dest.x = q->x;
      dest.y = q->y;
      dest.z = q->z;
      dir.x = dest.x - start.x;
      dir.y = 0;
      dir.z = dest.z - start.z;
      aim.v.x = dir.x;
      aim.v.y = dir.y;
      aim.v.z = dir.z;
      ap = &aim.v;
      unit_vector(ap);
      dir.x = ap->x;
      dir.y = ap->y;
      dir.z = ap->z;
      dir.x *= 3.0f;
      dir.y *= 3.0f;
      dir.z *= 3.0f;
      (&aim.v)->x = start.x + dir.x;
      (&aim.v)->y = start.y + dir.y;
      (&aim.v)->z = start.z + dir.z;
      actor_send_message(*((Actor **) (d + 0x24)), spawner, 0x6d, (int) (&aim.v), 0);
      spawner->height -= 1.0f;
      (*((Actor **) (d + 0x24)))->flags2 &= ~0x10004;
      body = (Body *) spawner->body;
      body->size.y -= 1.0f;
      body->step -= 1.0f;
      *((int *) (((char *) spawner) + 0x270)) = 4;
      spawner->field_100 = 0;
      spawner->class_flags = 0;
      return;

  }

}
