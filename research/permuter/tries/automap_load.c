/* automap_load: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/automap_load.c had 6 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void automap_load(void)
{
  int one = 1;
  int fresh;
  int reload;
  int restore;
  if (model_records[522].clump)
  {
    mem_layer_push(3, 0);
    fresh = 0;
    if (save_get_load_mode() == 0)
    {
      fresh = one && model_records[522].clump;
    }
    if (!fresh)
    {
 do { reload = 0; if ((save_get_load_mode() == one) || (save_get_load_mode() == 2)) { reload = 1; } } while (0);
      fresh = reload;
    }
    if (fresh)
    {
      automap_floor_table.scale = 0.002f;
      automap_floor_table.pan_x = 0;
      automap_floor_table.pan_y = 0;
      automap_floor_table.floor_count = 0;
      automap_floor_table.floor = 0;
      automap_load_floor_geometry();
      automap_state_restore(game_state);
      automap_save_vertex_colours();
      automap_build_grid();
      automap_build_rooms();
    }
    else
    {
      restore = 0;
      if ((save_get_load_mode() == 3) || (save_get_load_mode() == 4))
      {
        restore = 1;
      }
      if (restore)
      {
        automap_state_restore(game_state);
      }
    }
    automap_floor_table.floor = &automap_floor_table.floors[0];
    automap_floor_table.floor_index = 0;
    mem_layer_pop(3);
  }
}
