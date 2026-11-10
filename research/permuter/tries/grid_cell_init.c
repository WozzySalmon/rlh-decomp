/* grid_cell_init: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/grid_cell_init.c had 4 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
GridCell *grid_cell_init(GridCell *cell)
{
  int i;
  int j;
  int k;
  int lim;
  register GridCell *c asm("$4");
  c = cell;
  for (i = 8; i != (-1); i--)
  {
 do { ; } while (0);
  }

  k = 0;
  outer:
  for (j = 2; j != (-1); j--)
  {
    ;
  }


  lim = 2;
  inner:
  lim--;

  if (lim != (-1))
  {
    goto inner;
  }
  k--;
  if (k != lim)
  {
    goto outer;
  }
  return c;
}
