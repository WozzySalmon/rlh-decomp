/* world_lights_destroy: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/world_lights_destroy.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void world_lights_destroy(void)
{
  int i;
  int j;
  int new_var;
  int stride;
  int next;
  void **light;
  if (world_sections[31].world != 0)
  {
    char *base = (char *) actor_light_slots;
    char *frame = base + 20;
    char *lights = base + 4;
    new_var = (i = 0);
    for (new_var, stride = 24; i < 4; i = next)
    {
      next = i + 1;
      light = (void **) (lights + (i * 24));
      for (j = 3; j >= 0; j--)
      {
        RpLightDestroy(*light);
        light++;
      }

      RwFrameDestroy(*((void **) (frame + (i * stride))));
    }

  }
}
