/* collision_sheet_walls: decomp-permuter's try (2026-11-15): 40 words differ from the original's, where src/collision_sheet_walls.c has 42.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void collision_sheet_walls(Body *b)
{
  RwV3d e;
  RwV3d a;
  RwV3d c;
  body_place_from_matrix(b);
  ;
  a.x = b->pos.x + b->half_size.x;
  a.y = b->half_size.y + 0.0f;
  a.z = b->pos.z + b->half_size.z;
  c.x = b->pos.x - b->half_size.x;
  c.y = 0.0f - b->half_size.y;
  c.z = b->pos.z - b->half_size.z;
  collision_add_wall_segment(&a, &c, b->wall_kind, b->pos.y, b->pos.y + b->step);
}
