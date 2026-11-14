/* world_lights_for_atomic: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/world_lights_for_atomic.c had 23 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void world_lights_for_atomic(RwMatrix *inverse, void *sphere, float scale, float inverse_scale)
{
  int i;
  RwMatrix *new_var;
  void *light;
  for (i = 0; i < 5; i++)
  {
    light = ui_light;
    if (!light)
    {
      if (i < 4)
      {
        light = actor_light_slots[i].light;
      }
      else
      {
        light = extra_world_light;
      }
    }
    new_var = inverse;
    if (light)
    {
      rw_sky2_sector_add_light_to_vu_buffer(light, new_var, scale, inverse_scale, sphere);
    }
  }

}
