/* player_hit_clip: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/player_hit_clip.c had 3 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
int player_hit_clip(Player *p, Actor *from, int *side_out, int *flag)
{
  RwV3d a;
  RwV3d b;
  RwV3d *pa;
  RwV3d *pb;
  RwV3d *v;
  float ax;
  int side;
  if ((p->state == 0x1c) || (p->state == 0x15))
  {
    if (flag)
    {
      *flag = 0;
    }
    if ((player_down_flag != 1) && (p->state != 0x15))
    {
      return 0;
    }
    return player_down_clips[(rand_bell() < (ax = 0.0f)) ? (1) : (0)];
  }
  if (p->actor.attach)
  {
    v = (RwV3d *) (((char *) path_point_position(p->actor.attach)) + 0x20);
    ax = v->x;
  }
  else
  {
    ax = p->actor.forward.x;
    v = &p->actor.forward;
  }
  a.x = ax;
  a.y = v->y;
  a.z = v->z;
  if (p->actor.attach)
  {
    float bx;
    float by;
    float bz;
    v = path_point_position(p->actor.attach);
    bx = -v->x;
    by = -v->y;
    bz = -v->z;
    b.x = bx;
    b.y = by;
    b.z = bz;
  }
  else
  {
    float bx;
    float by;
    float bz;
    v = &p->actor.right;
    bx = -v->x;
    by = -v->y;
    bz = -v->z;
    b.x = bx;
    b.y = by;
    b.z = bz;
  }
  vec_rotate_y_table(&a, -0.78539816f);
  vec_rotate_y_table(&b, -0.78539816f);
  pa = (p->actor.attach) ? (actor_target_position(p->actor.attach)) : (&p->actor.pos);
  pb = (from->attach) ? (actor_target_position(from->attach)) : (&from->pos);
  side = hit_side(pa, &a, &b, pb, 0);
  if (flag)
  {
    *flag = 1;
  }
  if (side_out)
  {
    *side_out = side;
  }
  return player_hit_side_clips[side];
}
