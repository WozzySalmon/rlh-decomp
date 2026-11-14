/* actor_point_ahead: decomp-permuter's try (2026-11-14): 13 words differ from the original's, where src/actor_point_ahead.c has 31.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_point_ahead(RwV3d *out, Actor *actor, float distance)
{
  RwV3d point;
  float new_var;
  float new_var2;
  RwV3d offset;
  RwV3d forward;
  RwV3d *from;
  RwV3d *f;
  RwV3d *position;
  float new_var3;
  from = (actor->attach) ? ((RwV3d *) (((char *) path_point_position(actor->attach)) + 32)) : (&actor->forward);
  f = &forward;
  f->x = from->x;
  f->y = from->y;
  f->z = from->z;
  offset.x = distance * forward.x;
  offset.y = distance * forward.y;
  offset.z = distance * forward.z;
  position = (actor->attach) ? (actor_target_position(actor->attach)) : (&actor->pos);
  new_var = position->z;
  new_var2 = position->y;
 do { } while (0);
  new_var3 = position->x;
  out->x = (point.x = offset.x + new_var3);
  out->y = (point.y = offset.y + new_var2);
  out->z = (point.z = offset.z + new_var);
}
