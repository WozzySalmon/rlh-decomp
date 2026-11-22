/* translucent_plugin_destruct: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/translucent_plugin_destruct.c has 8.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void *translucent_plugin_destruct(void *object, int offset, int size)
{
  void *result = object;
  BspNode **new_var;
  void *new_var2;
  if (translucent_plugin_offset > 0)
  {
    char *data = new_var2 = fx_geometry_plugin_data(object);
    if ((*((BspNode **) data)) == 0)
    {
      return result;
    }
    if (result)
    {
      bsp_tree_free(*((BspNode **) data));
      new_var = (BspNode **) data;
      *new_var = 0;
    }
    else
    {
      bsp_tree_free(*((BspNode **) data));
      new_var = (BspNode **) data;
      *new_var = 0;
    }
  }
  return result;
}
