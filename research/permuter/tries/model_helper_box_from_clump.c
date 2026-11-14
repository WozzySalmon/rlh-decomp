/* model_helper_box_from_clump: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/model_helper_box_from_clump.c has 24.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int model_helper_box_from_clump(void *clump, RwBBox *box)
{
  HelperBoxData *new_var;
  HelperBoxData data;
  new_var = &data;
  memset(new_var, 0, 8);
  data.box = box;
  data.empty = 1;
  RpClumpForAllAtomics(clump, (void *) model_helper_atomic_add_to_box, new_var);
  return data.empty ^ 1;
}
