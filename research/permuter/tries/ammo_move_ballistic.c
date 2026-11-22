/* ammo_move_ballistic: decomp-permuter's try (2026-11-22): 17 words differ from the original's, where src/ammo_move_ballistic.c has 18.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void ammo_move_ballistic(Actor *a)
{
  AmmoRecord *r = &((Ammo *) a)->r;
  Slot S[10] __attribute__((aligned(16)));
  RwV3d *p;
  RwV3d *cp;
  float vy;
  float bx;
  float bz;
  float f;
  float tick;
  float sx;
  float sy;
  float sz;
  float px;
  float py;
  float pz;
  float s3x;
  float s3y;
  float qx;
  Slot *q;
  int owner_is_kind7;
  int flag;
  Actor *hit;
  vy = r->velocity.y - 0.32666668f;
  tick = 0.03333333507180214f;
  S[0].v.x = r->velocity.x * tick;
  r->velocity.y = vy;
  S[0].v.y = (vy * tick) - 0.005444445f;
  S[0].v.z = r->velocity.z * tick;
  p = (a->attach) ? (actor_target_position(a->attach)) : (&a->pos);
  sx = S[0].v.x;
  sy = S[0].v.y;
  px = p->x;
  S[1].v.x = px;
  py = p->y;
  S[1].v.y = py;
  pz = p->z;
  px = px + sx;
  S[2].v.x = px;
  py = py + sy;
  S[2].v.y = py;
  q = &S[5];
  S[1].v.z = pz;
  sz = S[0].v.z;
  ;
  S[2].v.z = pz + sz;
  S[5].v.x = sx;
  q->v.y = sy;
  q->v.z = S[0].v.z;
  asm __volatile__("lqc2 $vf5, 0(%0)\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvrsqrt Q, $vf0w, $vf4x\n\tvwaitq\n\tvmulq.xyz $vf5, $vf5, Q\n\tvnop\n\tsqc2 $vf5, 0(%0)" : : "r"(q) : "memory");
  S[0].v.x = q->v.x;
  S[0].v.y = q->v.y;
  S[0].v.z = q->v.z;
  if (!(r->flags & 0x100))
  {
    actor_spin_x(a, (int) (((*((float *) (&r->w7c))) * 2048.0f) / 360.0f));
  }
  owner_is_kind7 = a->owner && (a->owner->kind == 7);
  flag = owner_is_kind7 || (!scope_view_active);
  if (weapon_trace(a, &S[1].v, &S[2].v, (int *) (&S[9]), &S[3].v, &S[4].v, 0, flag))
  {
    if (r->flags & 0x80000)
    {
      S[1].v.y += 1.0f;
      *((float *) (&r->w7c)) = 0.0f;
      S[5].v.x = S[1].v.x;
      S[5].v.y = S[1].v.y;
      S[5].v.z = S[1].v.z;
      S[1].v.y = collision_floor_height_below(&q->v, 0, 10.0f) + 0.05f;
      actor_set_body_position(a, &S[1].v);
      r->flags |= 2;
      return;
    }
    hit = *((Actor **) (&S[9]));
    if (hit)
    {
      int kind = hit->kind;
      if (((kind == 0x18) || (kind == 7)) || (owner_is_kind7 && ((kind == 5) || (kind == 6))))
      {
        *((Actor **) (((char *) a) + 0x27c)) = hit;
        r->life_frames = 0;
        return;
      }
      if (a->attach)
      {
        p = (RwV3d *) (((char *) path_point_position(a->attach)) + 0x20);
        qx = p->x;
      }
      else
      {
        p = &a->forward;
        qx = p->x;
      }
      S[5].v.x = qx;
      S[5].v.y = p->y;
      S[5].v.z = p->z;
      {
        float nx = q->v.x;
        float ny = q->v.y;
        float nz = q->v.z;
        S[4].v.x = nx;
        S[4].v.y = ny;
        S[4].v.z = nz;
      }
    }
    else
    {
      *((Actor **) (((char *) a) + 0x27c)) = 0;
    }
    if (!(r->flags & 0xc0))
    {
      r->life_frames = 0;
    }
    else
    {
      S[5].v.x = r->velocity.x;
      S[5].v.y = r->velocity.y;
      S[5].v.z = r->velocity.z;
      if (6.0f < (((S[5].v.x * S[5].v.x) + (S[5].v.y * S[5].v.y)) + (S[5].v.z * S[5].v.z)))
      {
        actor_play_sound(0x191, a, 0, 0.0f, 0.0f, 0);
      }
      S[7].v.x = S[4].v.x;
      S[7].v.y = S[4].v.y;
      S[7].v.z = S[4].v.z;
      S[8].v.x = S[5].v.x;
      S[8].v.y = S[5].v.y;
      S[8].v.z = S[5].v.z;
      vec3_reflect(&S[6].v, &S[7].v, &S[8].v);
      f = (__builtin_fabsf(rand_bell()) * 0.5f) + 0.5f;
      bx = S[6].v.x;
      S[6].v.x = bx * f;
      S[6].v.y = S[6].v.y * f;
      bz = S[6].v.z;
      S[6].v.z = bz * f;
      r->velocity.x = S[6].v.x;
      r->velocity.y = S[6].v.y;
      r->velocity.z = S[6].v.z;
      S[7].v.x = S[6].v.x * 0.03333333507180214f;
      S[7].v.y = S[6].v.y * 0.03333333507180214f;
      S[7].v.z = S[6].v.z * 0.03333333507180214f;
      s3x = S[3].v.x + S[7].v.x;
      S[3].v.x = s3x;
      s3y = S[3].v.y + S[7].v.y;
      S[3].v.y = s3y;
      S[3].v.z += S[7].v.z;
      if (r->flags & 0x100)
      {
        weapon_orient_to_direction(a, &S[4].v);
      }
    }
    actor_set_body_position(a, &S[3].v);
  }
  else
  {
    Actor *child;
    actor_set_body_position(a, &S[2].v);
    if (r->flags & 0x100)
    {
      weapon_orient_to_direction(a, &S[0].v);
    }
    child = (Actor *) r->word6c;
    if (child)
    {
      cp = &child->pos;
      cp->x = S[2].v.x;
      cp->y = S[2].v.y;
      cp->z = S[2].v.z;
      child->flags |= 0x2000000;
    }
  }
}
