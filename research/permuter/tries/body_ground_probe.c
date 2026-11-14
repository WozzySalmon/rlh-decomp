/* body_ground_probe: decomp-permuter's try (2026-11-13): 34 words differ from the original's, where src/body_ground_probe.c has 35.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void body_ground_probe(Body *b)
{
  RwV3d from;
  RwV3d *new_var;
  float ground[4];
  new_var = &b->pos;
  if (b->ground_snapped)
  {
    b->ground_snapped = 0;
    return;
  }
  from.y = (*new_var).y - b->from_actor.y;
  from.z = (*new_var).z - b->from_actor.z;
  from.x = (*new_var).x - b->from_actor.x;
  from.y = from.y + 1.0f;
  if (collision_probe_down(&from, ground, 3.0f) == 1)
  {
    b->pos.y = ground[0] + b->from_actor.y;
  }
}
