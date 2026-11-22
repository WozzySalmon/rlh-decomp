/* creature_formation_step: decomp-permuter's try (2026-11-22): 17 words differ from the original's, where src/creature_formation_step.c has 18.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void creature_formation_step(Creature *creature)
{
  RwV3d *mt;
  Creature *leader;
  RwV3d slot;
  RwV3d a;
  RwV3d b;
  RwV3d *p;
  RwV3d *q;
  RwV3d *r;
  int squad;
  float spacing;
  float alert;
  float before;
  float after;
  float new_var;
  int walked;
  int clip;
  int *block = &creature->template_model;
  float v[8] __attribute__((aligned(16)));
  leader = formation_leader(creature);
  if (((block[0xc8 / 4] < 0) || (!leader)) || (leader == creature))
  {
    creature_set_state(creature, 0xd);
    return;
  }
  alert = creature_alert_level(leader);
  p = (creature->attach) ? (actor_target_position(creature->attach)) : (&creature->pos);
  slot.x = p->x;
  slot.y = p->y;
  slot.z = p->z;
  formation_offsets(block[0xc8 / 4], &squad, &spacing);
  spacing = spacing * 0.5f;
  if (((leader->state == 0x8000001) || (leader->state == 0x38000025)) || (leader->prev_state == 0x38000025))
  {
    creature_attack_target(creature, leader->target);
    return;
  }
  formation_slot_position(creature, &slot);
  if (alert == 0.0f)
  {
    walked = path_step_walk((Actor *) creature, &slot, spacing);
  }
  else
  {
    walked = path_step_run((Actor *) creature, (PathNode *) (&slot), spacing);
  }
  if (creature->move_target.y > (-1000.0f))
  {
    mt = &creature->move_target;
    q = &(*((RwV3d *) (((char *) creature) + 0xe0)));
    a.x = q->x;
    a.y = q->y;
    a.z = q->z;
    b.x = mt->x;
    b.y = mt->y;
    b.z = mt->z;
    {
      float *pa_ = v;
      float *pb_ = v + 4;
      pa_[0] = a.x;
      pa_[1] = a.y;
      pa_[2] = a.z;
      pa_[4] = b.x;
      pa_[5] = b.y;
      pa_[6] = b.z;
      asm __volatile__("lqc2 $vf4, 0(%1)\n\tlqc2 $vf5, 0(%2)\n\tvsub.xyz $vf5, $vf5, $vf4\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvsqrt Q, $vf4x\n\tvwaitq\n\tcfc2 $2, $vi22\n\tmtc1 $2, %0" : "=f"(before) : "r"(pa_), "r"(pb_) : "memory");
    }
    ;
    q = (creature->attach) ? (actor_target_position(creature->attach)) : (&creature->pos);
    a.x = q->x;
    a.y = q->y;
    a.z = q->z;
    b.x = slot.x;
    b.y = slot.y;
    b.z = slot.z;
    {
      float *pa_ = v;
      float *pb_ = v + 4;
      pa_[0] = a.x;
      pa_[1] = a.y;
      pa_[2] = a.z;
      pa_[4] = b.x;
      pa_[5] = b.y;
      pa_[6] = b.z;
      asm __volatile__("lqc2 $vf4, 0(%1)\n\tlqc2 $vf5, 0(%2)\n\tvsub.xyz $vf5, $vf5, $vf4\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvsqrt Q, $vf4x\n\tvwaitq\n\tcfc2 $2, $vi22\n\tmtc1 $2, %0" : "=f"(after) : "r"(pa_), "r"(pb_) : "memory");
    }
    ;
    {
      ActorArmor *armor = creature->armor;
      formation_limit_speed(creature, ((after - before) + (*((float *) (((char *) armor) + 8)))) / (*((float *) (((char *) armor) + 8))));
    }
  }
  else
  {
    mt = &creature->move_target;
  }
  if (walked && (alert == 0.0f))
  {
    RwV3d *face;
    float fx;
    r = (creature->attach) ? (actor_target_position(creature->attach)) : (&creature->pos);
    if (leader->attach)
    {
      face = (RwV3d *) (((char *) path_point_position(leader->attach)) + 32);
      fx = face->x;
    }
    else
    {
      face = &(*((RwV3d *) (((char *) leader) + 0x80)));
      fx = face->x;
    }
    do
    {
      b.x = fx;
    }
    while (0);
    do
    {
      b.y = face->y;
    }
    while (0);
    do
    {
      b.z = face->z;
    }
    while (0);
    {
      float *bp = (float *) (&b);
      float sx;
      float sy = r->y + bp[1];
      float sz = r->z + bp[2];
      sx = r->x + bp[0];
      do
      {
        a.x = sx;
        a.y = sy;
        a.z = sz;
      }
      while (0);
    }
    if (actor_turn_toward_point((Actor *) creature, &a, 0))
    {
      clip = creature->anim->clip;
      if (clip != 1)
      {
        if (!(creature->flags & 0x400000))
        {
          actor_start_clip((Actor *) creature, 1, 17);
        }
      }
      else
        if ((!block[0x70 / 4]) && (actor_clip_frame((Actor *) creature) == clip))
      {
        int fidget = creature_pick_idle_fidget(creature, creature_idle_fidget_clips);
        if (fidget)
        {
          actor_start_clip((Actor *) creature, fidget, 18);
        }
      }
    }
  }
  new_var = slot.x;
  creature->move_target.x = new_var;
  mt->y = slot.y;
  mt->z = slot.z;
}
