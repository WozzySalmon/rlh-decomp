/* fx_static_find_instance: decomp-permuter's try (2026-11-14): 7 words differ from the original's, where src/fx_static_find_instance.c has 17.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
FxStaticInstance *fx_static_find_instance(void *key)
{
  FxStaticInstance *new_var;
  int i;
  new_var = &fx_static_instances[i];
  for (i = 0; i < fx_static_count; i++)
  {
    if (fx_static_instances[i].key == key)
    {
      new_var = &fx_static_instances[i];
      return new_var;
    }
  }

  return 0;
}
