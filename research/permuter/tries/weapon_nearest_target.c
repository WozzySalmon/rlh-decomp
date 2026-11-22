/* weapon_nearest_target: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/weapon_nearest_target.c has 5.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void weapon_nearest_target(Actor *ammo)
{
  RwV3d mine;
  RwV3d c;
  RwV3d a;
  RwV3d b;
  RwV3d *q;
  RwV3d *p;
  Actor *cand;
  AmmoRecord *r;
  Actor *best;
  float v[8] __attribute__((aligned(16)));
  float *pb;
  float *pa;
  float best_dist;
  if (ammo->attach)
  {
    p = actor_target_position(ammo->attach);
  }
  else
  {
    p = &ammo->pos;
  }
  mine.x = p->x;
  mine.y = p->y;
  mine.z = p->z;
  r = &((Ammo *) ammo)->r;
  best = 0;
  best_dist = 1e37f;
  cand = kind_lists[0x4b].first;
  if (cand != 0)
  {
 do { pa = v; pb = v + 4; } while (0);
    for (; cand != 0; cand = cand->next_of_kind)
    {
      float d;
      q = (cand->attach) ? (actor_target_position(cand->attach)) : (&cand->pos);
      c.x = q->x;
      c.y = q->y;
      c.z = q->z;
      a.x = mine.x;
      a.y = mine.y;
      a.z = mine.z;
      b.x = c.x;
      b.y = c.y;
      b.z = c.z;
      v[0] = a.x;
      pa[1] = a.y;
      pa[2] = a.z;
      pa[4] = b.x;
      pa[5] = b.y;
      pa[6] = b.z;
      asm __volatile__("lqc2 $vf4, 0(%1)\n\tlqc2 $vf5, 0(%2)\n\tvsub.xyz $vf5, $vf5, $vf4\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvsqrt Q, $vf4x\n\tvwaitq\n\tcfc2 $2, $vi22\n\tmtc1 $2, %0" : "=f"(d) : "r"(pa), "r"(pb) : "$2", "memory");
      if (d < best_dist)
      {
        best_dist = d;
        best = cand;
      }
    }

  }
  r->homing_target = best;
}
