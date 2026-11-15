/* camera_light_setup: decomp-permuter's try (2026-11-15): 2 words differ from the original's, where src/camera_light_setup.c has 3.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void camera_light_setup(void)
{
  WorldSection *sections;
  void *world;
  int i;
  float colour[4];
  RwObject *view;
  RwObject *light;
  mem_layer_push(8, (int) world_sections[31].pool);
  sections = world_sections;
  world = sections[31].world;
  if (!world)
  {
    for (i = 0; i < 30; i++)
    {
      if (sections[i].name[0])
      {
        section_build(i, 0);
        break;
      }
    }

    world = world_sections[31].world;
  }
  collision_world = world;
  actor_grid_setup(&actor_grid, &world_sections[31].box_min);
  door_portals_clear();
  if (!extra_world_light)
  {
    extra_world_light = RpLightCreate(0x80);
  }
  if (extra_world_light)
  {
    memset(colour, 0, 16);
    RpLightSetColor(extra_world_light, (RwV3d *) colour);
    ((RwObject *) extra_world_light)->flags = 1;
    RpLightSetRadius(extra_world_light, 50.0f);
    rw_object_set_frame(extra_world_light, RwFrameCreate());
    RpWorldAddLight(world, extra_world_light);
    view = game_view;
    light = extra_world_light;
    RwFrameAddChild(view->parent, light->parent);
  }
  room_ambient.colour = 0;
  room_ambient.flags = 1;
  room_ambient.radius = 20.0f;
  room_ambient.intensity2 = 0;
  room_ambient.intensity = 0;
  sections_set_ambient_light_all(world_ambient_swap);
  mem_layer_pop(8);
}
