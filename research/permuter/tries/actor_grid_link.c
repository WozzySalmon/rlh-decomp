/* actor_grid_link: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/actor_grid_link.c had 5 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void actor_grid_link(ActorGrid *grid, Actor *actor, int cell)
{
  actor->grid_cell = cell;
  actor->grid_next = grid->cells[cell];
 do { grid->cells[cell] = actor; } while (0);
}
