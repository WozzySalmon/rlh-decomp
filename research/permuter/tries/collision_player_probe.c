/* collision_player_probe: decomp-permuter's try (2026-11-22): 18 words differ from the original's, where src/collision_player_probe.c has 27.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int collision_player_probe(Player *p, float distance)
{
  RwV3d back;
  RwV3d from;
  RwV3d to;
  LineIntersection line;
  RwV3d tmp;
  float new_var;
  RwV3d hit2;
  RwV3d hit;
  RwV3d scaled;
  RwV3d tp;
  RwV3d *forward;
  RwV3d *pos;
  RwMatrix *m;
  float fx;
  float best;
  float t;
  int r;
  if (p->actor.attach)
  {
    m = path_point_position(p->actor.attach);
    fx = m->at.x;
    from.x = fx;
    forward = &m->at;
  }
  else
  {
    fx = p->actor.forward.x;
    from.x = fx;
    forward = &p->actor.forward;
  }
  from.y = forward->y;
  from.z = forward->z;
  back.y = 0.0f;
  back.x = from.x * (-distance);
  back.y = (-distance) * back.y;
  back.z = from.z * (-distance);
  best = 0.0f;
  if (p->actor.attach)
  {
    pos = actor_target_position(p->actor.attach);
  }
  else
  {
    pos = &p->actor.pos;
  }
  line.type = 1;
  back.x = back.x + pos->x;
  back.y = back.y + pos->y;
  back.z = back.z + pos->z;
  from.x = back.x;
  from.y = back.y + 1.0f;
  from.z = back.z;
  to.x = back.x;
  to.y = back.y - 1.0f;
  to.z = back.z;
  line.start = (tmp = from);
  line.end = (tmp = to);
  best = -1.0f;
  rw_world_line_intersect(collision_world, &line, line_steep_hit_cb, &best);
  r = 0;
  new_var = 0.0f;
  if (new_var <= best)
  {
    t = best;
    scaled.x = (1.0f - t) * from.x;
    scaled.y = (1.0f - t) * from.y;
    scaled.z = (1.0f - t) * from.z;
    tp.x = t * to.x;
    tp.y = t * to.y;
    tp.z = t * to.z;
    hit.x = scaled.x + tp.x;
    hit.y = scaled.y + tp.y;
    hit.z = scaled.z + tp.z;
    hit2.x = hit.x;
    hit2.y = hit.y;
    hit2.z = hit.z;
    best = hit.y - back.y;
    r = 1;
  }
  return r;
}
