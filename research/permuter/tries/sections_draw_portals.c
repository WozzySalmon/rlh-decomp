/* sections_draw_portals: decomp-permuter's try (2026-11-14): 18 words differ from the original's, where src/sections_draw_portals.c has 50.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void sections_draw_portals(int section)
{
  int i;
  int next;
  void *world;
  int d;
  Actor *door;
  if (((unsigned int) section) >= 31)
  {
    return;
  }
  world_sections[section].flags |= 0x20;
  i = 0;
  if (door_portal_count > 0)
  {
    portal_loop:
    {
      next = -1;
      if (trigger_get(door_portals[i].trigger))
      {
        if (section == door_portals[i].alt_a)
        {
          next = door_portals[i].alt_b;
        }
        if (section == door_portals[i].alt_b)
        {
          next = door_portals[i].alt_a;
        }
      }
      else
      {
        if (section == door_portals[i].section_a)
        {
          next = door_portals[i].section_b;
        }
        if (section == door_portals[i].section_b)
        {
          next = door_portals[i].section_a;
        }
      }
      if ((next != (-1)) && (!(world_sections[next].flags & 0x20)))
      {
        do
        {
          if (trigger_get(door_portals[i].key))
          {
            d = door_portals[i].door_count - 1;
            if (d != (-1))
            {
              do
              {
                door = door_portals[i].doors[d];
                if (door->anim->clump != 0)
                {
                  if (!camera_sphere_visible(&game_camera, (door->attach != 0) ? (actor_target_position(door->attach)) : (&door->pos), 0, door->bounding_radius * 2.0f))
                  {
                    if (door)
                    {
                      d--;
                      continue;
                    }
                    else
                    {
                      d--;
                      continue;
                    }
                  }
                }
                if (!portal_door_open(door))
                {
                  sections_draw_portals(next);
                }
                break;
              }
              while (d != (-1));
            }
          }
        }
        while (0);
      }
      i++;
      if (i < door_portal_count)
      {
        goto portal_loop;
      }
    }

  }
  world = world_sections[section].world;
  view_end_update();
  RpWorldAddCamera(world, game_view);
  view_begin_update();
  translucent_bsp_stream_read_entry(world);
  translucent_draw_section(world);
  RpWorldRemoveCamera(world, game_view);
}
