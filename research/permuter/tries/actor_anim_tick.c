/* actor_anim_tick: decomp-permuter's try (2026-11-22): 100 words differ from the original's, where src/actor_anim_tick.c has 162.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_anim_tick(Actor *actor)
{
  RwV3d moved;
  unsigned char new_var3;
  float new_var;
  float new_var2;
  unsigned char report;
  AnimState *anim = actor->anim;
  if (anim == 0)
  {
    return;
  }
  anim_update(anim, &moved, &report);
  if (report & 1)
  {
    RwV3d a;
    float speed = actor->speed;
    if (speed != 0.0f)
    {
      moved.x = moved.x * speed;
      moved.y = moved.y * speed;
      moved.z = moved.z * speed;
    }
    if (actor->flags2 & 0x40000000)
    {
      RwV3d b;
      RwV3d d;
      RwV3d np;
      RwV3d v;
      RwV3d *p;
      float r;
      float ang;
      float dist;
      int idx;
      p = (actor->attach) ? (actor_target_position(actor->attach)) : (&actor->pos);
      v3_copy(&a, p);
      if ((*((Actor **) (((char *) actor) + 0x27c))) != 0)
      {
        Actor *t = *((Actor **) (((char *) actor) + 0x27c));
 do { p = (t->attach) ? (actor_target_position(t->attach)) : (&t->pos); v3_copy(&b, p); } while (0);
      }
      else
      {
        v3_copy(&b, &(*((RwV3d *) (((char *) actor) + 0x280))));
      }
      v3_sub(&d, &a, &b);
      new_var = d.z;
      r = vu0_sqrt((d.x * d.x) + (new_var * new_var));
      ang = atan2f(new_var, d.x);
      ang = (moved.x / r) + ang;
      dist = r - moved.z;
      d.y = d.y + moved.y;
      actor->flags2 &= ~0x40000000;
      idx = ((int) ((ang * 2048.0f) / 6.2831855f)) & 0x7ff;
      new_var2 = cos_table[idx];
      d.x = dist * new_var2;
      d.z = dist * sin_table[idx];
      v3_add(&np, &b, &d);
      v3_sub(&v, &np, &a);
      v3_copy(&actor->velocity, &v);
    }
    else
      if (actor->flags2 & 0x00400000)
    {
      float len;
      {
        RwV3d *t = &a;
        v3_copy(t, &moved);
        len = vu0_length(t);
      }
      actor->flags2 &= ~0x00400000;
      v3_mul(&actor->velocity, &actor->velocity, len);
    }
    else
    {
      RwV3d sum2;
      RwV3d sum1;
      RwV3d px;
      RwV3d py;
      RwV3d pz;
      RwMatrix *m = (actor->attach) ? ((RwMatrix *) path_point_position(actor->attach)) : ((RwMatrix *) (&actor->right));
      v3_scale(&px, &m->right, moved.x);
      v3_scale(&py, &m->up, moved.y);
      v3_add(&sum1, &px, &py);
      v3_scale(&pz, &m->at, moved.z);
      v3_add(&sum2, &sum1, &pz);
      v3_copy(&a, &sum2);
      if (actor->flags2 & 0x00800000)
      {
        actor->flags2 &= ~0x00800000;
        v3_add(&actor->velocity, &actor->velocity, &a);
      }
      else
      {
        v3_copy(&actor->velocity, &a);
      }
    }
  }
  else
    if (report & 2)
  {
    if (!(actor->flags2 & 0x00800000))
    {
      actor->velocity.x = 0.0f;
      actor->velocity.z = 0.0f;
      actor->velocity.y = 0.0f;
    }
  }
  new_var3 = report;
  if (new_var3 & 4)
  {
    actor->flags &= ~0x400000;
  }
  anim = actor->anim;
  if ((anim->playing != 0) && (anim->record->track != 0))
  {
    actor_clip_events(actor, 0);
  }
  anim = actor->anim;
  if ((anim->upper_playing != 0) && (((ClipRecord *) anim->upper_record)->track != 0))
  {
    actor_clip_events(actor, 1);
  }
}
