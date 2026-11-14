/* creature_dead_fade_step: decomp-permuter's try (2026-11-14): 33 words differ from the original's, where src/creature_dead_fade_step.c has 58.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void creature_dead_fade_step(Creature *creature)
{
  int *new_var;
  DeadFade *fade = (DeadFade *) creature->partner;
  RwV3d *p;
  int new_var2;
  RwV3d at;
  if (!((DeadFade *) creature->partner))
  {
    return;
  }
  fade->progress += ((DeadFade *) creature->partner)->rate;
  p = (creature->attach) ? (actor_target_position(creature->attach)) : (&creature->pos);
  at.x = p->x;
  at.y = p->y;
  at.z = p->z;
  creature->flags |= 0x2000000;
  new_var = creature->partner;
  creature->pos.x = at.x;
  at.y = ((DeadFade *) creature->partner)->base_y - ((*((DeadFade *) new_var)).progress * ((DeadFade *) new_var)->depth);
  creature->pos.y = at.y;
  creature->pos.z = at.z;
  if (((DeadFade *) creature->partner)->progress >= 1.0f)
  {
    if (1)
    {
    }
    ((DeadFade *) new_var)->active = 0;
    new_var2 = ((DeadFade *) creature->partner)->sound;
    creature->flags &= 0xfeffffff;
    if (((DeadFade *) new_var)->sound)
    {
      actor_sound_stop(new_var2, 0.0f);
      ((DeadFade *) new_var)->sound = 0;
    }
  }
}
