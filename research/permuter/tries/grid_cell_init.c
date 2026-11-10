/* grid_cell_init: decomp-permuter's try (2026-11-10): 0 words differ from the original's, where src/grid_cell_init.c has 4.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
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
