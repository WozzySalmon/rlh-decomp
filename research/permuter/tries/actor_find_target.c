/* actor_find_target: decomp-permuter's try (2026-11-22): 2 words differ from the original's, where src/actor_find_target.c has 4.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
Actor *actor_find_target(Actor *self, int cls, Actor *prefer, int flag, float angle, float range)
{
  float dist;
  float reply;
  int behind;
  float best_far_dist = 1e16f;
  float best_cone_dist = 1e16f;
  float best_alt_dist = 1e16f;
  Actor *best_alt = 0;
  Actor *best_far = 0;
  Actor *best_cone = 0;
  float reach;
  float prefer_dist;
  ActorArmor *armor;
  Actor *cand;
  Actor *result;
  RwV3d a;
  RwV3d b;
  float t[8] __attribute__((aligned(16)));
  if (flag & 8)
  {
    reach = 12.0f;
  }
  else
  {
    reach = (float) ((ActorArmor *) (*((struct ActorArmor **) (((char *) self) + 0x268))))->field_14;
    if (reach < ((float) (((ActorArmor *) (*((struct ActorArmor **) (((char *) self) + 0x268))))->field_1c << 1)))
    {
      reach = ((float) ((ActorArmor *) (*((struct ActorArmor **) (((char *) self) + 0x268))))->field_1c) * 2.0f;
    }
  }
  if (range < reach)
  {
    reach = range;
  }
  if (prefer != 0)
  {
    int can = actor_can_target(self, prefer, reach, &dist, flag);
    int not_flag1 = !(flag & 1);
    if (not_flag1 && actor_in_view_cone(self, prefer, angle, 0))
    {
      if (can != 0)
      {
        return prefer;
        if (1)
        {
        }
      }
      prefer = 0;
    }
    else
      if (can == 0)
    {
      prefer = 0;
    }
    else
    {
      RwV3d *p;
      RwV3d *q;
      p = (self->attach) ? (actor_target_position(self->attach)) : (&self->pos);
      a.x = p->x;
      a.y = p->y;
      a.z = p->z;
      q = (prefer->attach) ? (actor_target_position(prefer->attach)) : (&prefer->pos);
      b.x = q->x;
      b.y = q->y;
      b.z = q->z;
      {
        float *pa_ = t;
        float *pb_ = t + 4;
        pa_[0] = a.x;
        pa_[1] = a.y;
        pa_[2] = a.z;
        pa_[4] = b.x;
        pa_[5] = b.y;
        pa_[6] = b.z;
        asm __volatile__("lqc2 $vf4, 0(%1)\n\tlqc2 $vf5, 0(%2)\n\tvsub.xyz $vf5, $vf5, $vf4\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvsqrt Q, $vf4x\n\tvwaitq\n\tcfc2 $2, $vi22\n\tmtc1 $2, %0" : "=f"(prefer_dist) : "r"(pa_), "r"(pb_) : "memory");
      }
      ;
    }
  }
  {
    ActorQuery query;
    actor_query_around(&query, self, reach, 0.0f);
    actor_query_set_filter(&query, cls);
    actor_query_set_options(&query, 4);
    while ((cand = actor_query_iterate(&query)) != 0)
    {
      int in_cone;
      int seen;
      float sight;
      float wide;
      if (actor_can_target(self, cand, reach, &dist, flag) == 0)
      {
        continue;
      }
      armor = (ActorArmor *) (*((struct ActorArmor **) (((char *) self) + 0x268)));
      behind = 0;
      in_cone = dist <= ((float) armor->field_14);
      reply = 0.0f;
      sight = (float) armor->field_1c;
      actor_send_message(cand, self, 0x39, (int) (&reply), 0);
      sight = sight * reply;
      if (((float) ((ActorArmor *) (*((struct ActorArmor **) (((char *) self) + 0x268))))->field_14) < sight)
      {
        wide = sight;
      }
      else
      {
        wide = (float) ((ActorArmor *) (*((struct ActorArmor **) (((char *) self) + 0x268))))->field_14;
      }
      seen = dist <= sight;
      if (in_cone && (angle < 360.0f))
      {
        in_cone = actor_in_view_cone(self, cand, angle, &behind);
      }
      if (flag & 2)
      {
        behind = 0;
      }
      if (cand->kind == 0x06)
      {
        if ((*((int *) (((char *) cand) + 0x1dc))) == 0)
        {
          dist = dist + wide;
        }
        else
          if ((*((Actor **) (((char *) cand) + 0x27c))) == self)
        {
          dist = dist - wide;
        }
      }
      else
        if (self != controlled_actor)
      {
        if ((*((Actor **) (((char *) cand) + 0x27c))) == self)
        {
          dist = dist - wide;
        }
      }
      if (in_cone)
      {
        if (dist < best_alt_dist)
        {
          best_alt = cand;
          best_alt_dist = dist;
        }
        if ((((flag & 1) && (cand != prefer)) && (prefer_dist <= dist)) && (dist < best_cone_dist))
        {
          best_cone = cand;
          best_cone_dist = dist;
        }
      }
      else
        if (seen || (behind != 0))
      {
        if (dist < best_far_dist)
        {
          best_far = cand;
          best_far_dist = dist;
        }
      }
    }

  }
  if (best_cone != 0)
  {
    best_far = best_cone;
  }
  else
    if (best_alt != 0)
  {
    best_far = best_alt;
  }
  if (best_far != 0)
  {
    return best_far;
  }
  result = best_far;
  if (prefer != 0)
  {
    result = ((*((int *) (((char *) prefer) + 0x270))) == 0x04000007) ? (0) : (prefer);
    return result;
  }
}
