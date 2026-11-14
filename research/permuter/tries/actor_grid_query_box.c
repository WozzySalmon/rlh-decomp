/* actor_grid_query_box: decomp-permuter's try (2026-11-14): 48 words differ from the original's, where src/actor_grid_query_box.c has 52.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
Actor *actor_grid_query_box(float half, void *grid_, RwV3d *centre, void *query_)
{
  ActorGrid *grid = grid_;
  GridQuery *query = query_;
  RwV3d corner;
  corner.x = centre->x - half;
  corner.y = centre->y - half;
  corner.z = centre->z - half;
  query->row_start = actor_grid_cell(grid, &corner);
  half = centre->x;
  corner.x = half + half;
  corner.y = centre->y + half;
  corner.z = centre->z + half;
  query->end = actor_grid_cell(grid, &corner) + 1;
  query->cell = query->row_start;
  return actor_grid_next(grid, query);
}
