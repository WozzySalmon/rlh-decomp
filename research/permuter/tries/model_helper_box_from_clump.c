/* model_helper_box_from_clump: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/model_helper_box_from_clump.c had 24 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
int model_helper_box_from_clump(void *clump, RwBBox *box)
{
  HelperBoxData *new_var;
  HelperBoxData data;
  new_var = &data;
  memset(new_var, 0, 8);
  data.box = box;
  data.empty = 1;
  RpClumpForAllAtomics(clump, (void *) model_helper_atomic_add_to_box, &data);
  return data.empty ^ 1;
}
