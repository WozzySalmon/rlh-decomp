/* collision_sphere_world: decomp-permuter's try (2026-11-15): 11 words differ from the original's, where src/collision_sphere_world.c has 43.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void collision_sphere_world(RwV3d *centre, RwV3d *out, float radius)
{
  SphereIntersection s;
  float new_var6;
  RwV3d *new_var5;
  RwV3d *new_var4;
  RwV3d new_var2;
  float new_var3;
  SpherePush push;
  volatile int pad;
  float new_var;
  s.type = 3;
  s.centre = (new_var2 = *centre);
  s.radius = radius * 1.5f;
  push.centre.x = centre->x;
  new_var5 = centre;
  push.centre.y = new_var5->y;
  push.centre.z = new_var5->z;
  push.radius = radius;
  rw_world_line_intersect(collision_world, (LineIntersection *) (&s), collision_sphere_triangle_cb, &push);
  new_var6 = push.centre.z - new_var5->z;
  new_var3 = push.centre.y - new_var5->y;
  new_var4 = out;
  new_var = push.centre.x - new_var5->x;
  out->x = new_var;
  out->y = new_var3;
  new_var4->z = new_var6;
}
