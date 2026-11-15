/* actor_grid_cell: decomp-permuter's try (2026-11-15): 23 words differ from the original's, where src/actor_grid_cell.c has 26.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int actor_grid_cell(ActorGrid *grid, RwV3d *position)
{
  int x = (int) position->x;
  int z = (int) position->z;
  x -= grid->origin_x;
  z -= grid->origin_z;
  if (x < 0)
  {
    x = 0;
  }
  else
    if (grid->max_x < x)
  {
    x = grid->max_x;
  }
  if (z < 0)
  {
    if (1)
    {
    }
    z = 0;
  }
  else
    if (!(grid->max_z < z))
  {
    ;
  }
  else
  {
    z = grid->max_z;
  }
  return ((z >> 2) << 5) + (grid->max_x >> 2);
}
