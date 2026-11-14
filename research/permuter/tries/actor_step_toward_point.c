/* actor_step_toward_point: decomp-permuter's try (2026-11-14): 37 words differ from the original's, where src/actor_step_toward_point.c has 39.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_step_toward_point(Actor *actor, RwV3d *point, float speed)
{
  RwV3d d;
  RwV3d *me;
  float v[4] __attribute__((aligned(16)));
  float dx;
  float dy;
  float dz;
  me = (actor->attach) ? (actor_target_position(actor->attach)) : (&actor->pos);
  dx = me->x;
  dy = me->y;
  dz = me->z;
  d.x = point->x - dx;
  d.y = point->y - dy;
  d.z = point->z - dz;
  v[0] = d.x;
  v[1] = d.y;
  v[2] = d.z;
  d.z = v[2];
  normalize_vu0(v);
  d.x = v[0];
 do { d.y = v[1]; v[0] = speed * d.x; } while (0);
  v[1] = speed * d.y;
  v[2] = speed * d.z;
  actor->velocity.x = v[0];
  actor->velocity.y = v[1];
  actor->velocity.z = v[2];
}
