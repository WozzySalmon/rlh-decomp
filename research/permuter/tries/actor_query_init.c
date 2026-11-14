/* actor_query_init: decomp-permuter's try (2026-11-13): 28 words differ from the original's, where src/actor_query_init.c has 50.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_query_init(ActorQuery *query, int a1, RwV3d *centre, float radius, float cone)
{
  float new_var;
  new_var = query->cone;
  query->viewer = (Actor *) a1;
  query->centre = *centre;
  query->radius = radius;
  query->cone = cone;
  if (cone < 0.0f)
  {
    do
    {
      cone += 360.0f;
    }
    while (cone < 0.0f);
    query->cone = cone;
  }
  if (query->cone >= 360.0f)
  {
    float c = new_var;
    float d;
    do
    {
      d = c - 360.0f;
      c = d;
    }
    while (d >= 360.0f);
    query->cone = d;
  }
  query->options = 0;
  query->kind = 0;
  query->kind_excluded = 0;
  query->type = 0;
  query->type_excluded = 0;
  query->class_any = 0;
  query->class_none = 0;
  query->current = 0;
  query->skip = 0;
}
