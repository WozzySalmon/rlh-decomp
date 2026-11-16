/* anim_find_hierarchy_cb: decomp-permuter's try (2026-11-16): 2 words differ from the original's, where src/anim_find_hierarchy_cb.c has 10.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void *anim_find_hierarchy_cb(void *atomic, Hierarchy **out)
{
  Hierarchy *h = RpSkinAtomicGetHAnimHierarchy(atomic);
  int new_var;
  void *new_var2;
  void *new_var3;
  new_var++;
  new_var = !h;
  new_var--;
  if (new_var)
  {
    new_var3 = (new_var2 = atomic);
    *out = h;
    return new_var3;
  }
  new_var = 0;
  return new_var;
}
