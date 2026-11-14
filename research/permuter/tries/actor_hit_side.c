/* actor_hit_side: decomp-permuter's try (2026-11-13): 48 words differ from the original's, where src/actor_hit_side.c has 51.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int actor_hit_side(Actor *actor, RwV3d *from, int two_way)
{
  RwV3d facing;
  float new_var;
  void *new_var2;
  RwV3d side;
  RwV3d *pos;
  RwMatrix *m;
  if (actor->attach)
  {
    pos = actor_target_position(actor->attach);
  }
  else
  {
    pos = &actor->pos;
  }
  new_var2 = actor->attach;
  if (new_var2)
  {
    m = (RwMatrix *) path_point_position(actor->attach);
    facing = m->at;
  }
  else
  {
  }
  if (new_var2)
  {
    m = (RwMatrix *) path_point_position(actor->attach);
    side.x = -(*m).right.x;
    facing = actor->forward;
    new_var = -m->right.z;
    side.y = -m->right.y;
    side.z = new_var;
  }
  else
  {
    side.x = -actor->right.x;
    side.y = -actor->right.y;
    side.z = -actor->right.z;
  }
  return hit_side(pos, &facing, &side, from, two_way);
}
