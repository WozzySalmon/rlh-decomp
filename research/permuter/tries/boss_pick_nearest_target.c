/* boss_pick_nearest_target: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/boss_pick_nearest_target.c has 5.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void boss_pick_nearest_target(Creature *creature)
{
  RwV3d mine;
  RwV3d theirs;
  RwV3d arg_a;
  RwV3d arg_b;
  float v[8] __attribute__((aligned(16)));
  float *pa;
  float *pb;
  RwV3d *p;
  Actor *candidate;
  Actor *best;
  float best_distance;
  int new_var;
  float distance;
  p = (creature->attach) ? (actor_target_position(creature->attach)) : (&creature->pos);
  mine.x = p->x;
  mine.y = p->y;
  mine.z = p->z;
  new_var = 0x4b;
  best = 0;
  best_distance = 1.0e37f;
  candidate = kind_lists[new_var].first;
  if (candidate)
  {
    pa = v;
 do { pb = pa - -4; } while (0);
    do
    {
      RwV3d *q;
      if (candidate->attach)
      {
        q = actor_target_position(candidate->attach);
      }
      else
      {
        q = &candidate->pos;
      }
      theirs.x = q->x;
      theirs.y = q->y;
      theirs.z = q->z;
      arg_a.x = mine.x;
      arg_a.y = mine.y;
      arg_a.z = mine.z;
      arg_b.x = theirs.x;
      arg_b.y = theirs.y;
      arg_b.z = theirs.z;
      v[0] = arg_a.x;
      pa[1] = arg_a.y;
      pa[2] = arg_a.z;
      pa[4] = arg_b.x;
      pa[5] = arg_b.y;
      pa[6] = arg_b.z;
      asm __volatile__("lqc2 $vf4, 0(%1)\n\tlqc2 $vf5, 0(%2)\n\tvsub.xyz $vf5, $vf5, $vf4\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvsqrt Q, $vf4x\n\tvwaitq\n\tcfc2 $2, $vi22\n\tmtc1 $2, %0" : "=f"(distance) : "r"(pa), "r"(pb) : "$2", "memory");
      if (distance < best_distance)
      {
        best_distance = distance;
        best = candidate;
      }
      candidate = candidate->next_of_kind;
    }
    while (candidate);
  }
  boss_nearest_target = best;
}
