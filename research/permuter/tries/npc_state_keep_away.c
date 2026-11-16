/* npc_state_keep_away: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/npc_state_keep_away.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int npc_state_keep_away(Actor *actor)
{
  char *d = ((char *) actor) + 0x168;
  Actor *target = *((Actor **) (((char *) actor) + 0x27c));
  float range;
  RwV3d point;
  RwV3d *p;
  int next_state;
  if (actor->flags2 & 0x100000)
  {
    *((float *) (d + 200)) += 1.0f / 30.0f;
    if ((*((float *) (d + 200))) > 3.0f)
    {
      actor_start_idle(actor);
 do { next_state = 2; } while (0);
      *((int *) (d + 200)) = 0;
      goto set_state;
    }
  }
  else
    if ((!(actor->flags2 & 0x20000)) && ((*((float *) (d + 200))) > 0.0f))
  {
    *((float *) (d + 200)) -= 1.0f / 30.0f;
  }
  if ((target == 0) || (target->flags & 0x1000001))
  {
    next_state = 4;
    goto set_state;
  }
  range = (float) (*((unsigned int *) (d + 0x2c)));
  if (range < 10.0f)
  {
    range = 10.0f;
  }
  p = (target->attach) ? (actor_target_position(target->attach)) : (&target->pos);
  point.x = p->x;
  point.y = p->y;
  point.z = p->z;
  if (actor_keep_away(actor, &point, range))
  {
    next_state = 4;
    set_state:
    *((int *) (((char *) actor) + 0x270)) = next_state;

  }
}
