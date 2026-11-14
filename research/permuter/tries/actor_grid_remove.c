/* actor_grid_remove: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/actor_grid_remove.c has 15.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_grid_remove(ActorGrid *grid, Actor *actor)
{
  Actor *new_var;
  Actor **head = &grid->cells[actor->grid_cell];
  Actor *cur = *head;
  Actor *next = actor->grid_next;
  Actor *n;
  if (actor == cur)
  {
    *head = next;
    return;
  }
  if ((cur == 0) || (cur == next))
  {
    return;
  }
  n = cur->grid_next;
  for (;;)
  {
    if (n == actor)
    {
      cur->grid_next = next;
      n = next;
    }
    cur = n;
    new_var = cur;
    n = next;
    if (new_var == 0)
    {
      break;
    }
    cur = new_var;
    if (new_var == n)
    {
      break;
    }
    n = cur->grid_next;
  }

}
