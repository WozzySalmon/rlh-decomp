/* creature_flee_or_hold: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/creature_flee_or_hold.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void creature_flee_or_hold(Creature *creature)
{
  Actor *actor = (Actor *) creature;
  char *d = ((char *) actor) + 0x168;
  AiInfo *info;
  Actor *target;
  RwV3d here;
  RwV3d there;
  RwV3d *p;
  RwV3d *q;
  RwV3d ca __attribute__((aligned(16)));
  RwV3d cb __attribute__((aligned(16)));
  float answer;
  float range;
  float distance;
  float v[8] __attribute__((aligned(16)));
  float *pa;
  int tmp;
  float *pb;
  target = actor_find_target(actor, 3, 0, 1, 360.0f, 999.9f);
  info = (*((AiRecord **) (d + 228)))->info;
  if (!target)
  {
    creature->state = 0xd;
    return;
  }
  p = (actor->attach) ? (actor_target_position(actor->attach)) : (&actor->pos);
  here.x = p->x;
  here.y = p->y;
  here.z = p->z;
  q = (target->attach) ? (actor_target_position(target->attach)) : (&target->pos);
  there.x = q->x;
  there.y = q->y;
  there.z = q->z;
  if (((int) info->flags) < 0)
  {
    ca.x = here.x;
    ca.y = here.y;
    ca.z = here.z;
    cb.x = there.x;
    cb.y = there.y;
    cb.z = there.z;
    pa = v;
    pa[0] = ca.x;
    pa[1] = ca.y;
    pa[2] = ca.z;
    pa[4] = cb.x;
    pa[5] = cb.y;
    pa[6] = cb.z;
    pb = pa + 4;
    asm __volatile__("lqc2 $vf4, 0(%2)\n\tlqc2 $vf5, 0(%3)\n\tvsub.xyz $vf5, $vf5, $vf4\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvsqrt Q, $vf4x\n\tvwaitq\n\tcfc2 %1, $vi22\n\tmtc1 %1, %0" : "=f"(distance), "=r"(tmp) : "r"(pa), "r"(pb) : "memory");
    actor_send_message(actor, 0, 0x39, (int) (&answer), 0);
    range = 12.0f;
    if (answer < 1.0f)
    {
      range = 10.0f;
    }
    if (distance < range)
    {
      actor_keep_away(actor, &there, range);
      return;
    }
    if (1.0f <= answer)
    {
      actor_start_idle(actor);
    }
  }
  tmp = actor_close_in_on_target(actor, target, 1.0f, 0.0f, 0);
  if (tmp)
  {
    actor_start_idle(actor);
  }
}
