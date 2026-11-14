/* automap_free_room_buffers: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/automap_free_room_buffers.c has 1.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void automap_free_room_buffers(void)
{
  int loading;
  int new_var6;
  int i;
  char *new_var4;
  AutomapFloorTable *table;
  char *cursor;
  void **new_var2;
  int new_var3;
  void *new_var7;
  char *new_var5;
  int new_var;
  if (automap_loaded)
  {
    new_var = save_get_load_mode();
    loading = 0;
    new_var3 = new_var;
    if ((new_var3 == 3) || (save_get_load_mode() == 4))
    {
      loading = 1;
    }
    if (loading)
    {
      automap_restore_vertex_colours();
    }
    else
    {
      mem_layer_push(3, 0);
      i = 0;
      table = &automap_floor_table;
      if (automap_floor_table.floor_count > 0)
      {
        cursor = (char *) (&table->floors[0].parts);
        do
        {
          new_var4 = cursor;
          new_var5 = cursor - 12;
          new_var7 = *((void **) new_var5);
          if (new_var7)
          {
            mem_free_tracked(*((void **) new_var5));
            *((void **) (cursor + -12)) = 0;
          }
          if (*((void **) (cursor - 48)))
          {
            mem_free_tracked(*((void **) (cursor - 48)));
            *((void **) (cursor - 48)) = 0;
          }
          if (*((void **) (new_var4 - 4)))
          {
            mem_free_tracked(*((void **) (new_var4 + -4)));
            new_var6 = 4;
            *((void **) (new_var4 - new_var6)) = 0;
          }
          new_var2 = (void **) new_var4;
          if (*((void **) new_var4))
          {
            mem_free_tracked(*((void **) new_var4));
            *new_var2 = 0;
          }
          *((void **) (new_var4 - 24)) = 0;
          *((void **) (new_var4 - 20)) = 0;
          cursor += 476;
          i++;
        }
        while (i < automap_floor_table.floor_count);
      }
      automap_floor_table.floor = 0;
      automap_state_drop();
      automap_loaded = 0;
      memset(&automap_floor_table, 0, 5268);
      mem_layer_pop(3);
    }
  }
}
