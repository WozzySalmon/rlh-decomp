/* actor_grid_link: decomp-permuter's try (2026-11-13): 0 words differ from the original's, where src/actor_grid_link.c has 5.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_grid_link(ActorGrid *grid, Actor *actor, int cell)
{
  actor->grid_cell = cell;
  actor->grid_next = grid->cells[cell];
 do { grid->cells[cell] = actor; } while (0);
}
