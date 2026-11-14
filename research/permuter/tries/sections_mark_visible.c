/* sections_mark_visible: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/sections_mark_visible.c had 30 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void sections_mark_visible(int section)
{
  int i;
  int next;
  int d;
  Actor *door;
  d = 0;
  sections_mark_depth++;
  world_sections[section].flags = 0x2;
  i = 0;
  if (door_portal_count > d)
  {
    portal_loop:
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
    do
    {
      if (next != (-1))
      {
        if (((game_state != 6) && (sections_mark_depth == 1)) && (world_sections[next].flags & 0x1))
        {
          world_sections[next].flags = 0x4;
        }
        if ((!(world_sections[next].flags & 0x2)) && trigger_get(door_portals[i].key))
        {
          d = door_portals[i].door_count;
          while ((--d) != (-1))
          {
            door = door_portals[i].doors[d];
            if (door->anim->clump != 0)
            {
              if (!camera_sphere_visible(&game_camera, (door->attach != 0) ? (actor_target_position(door->attach)) : (&door->pos), 0, door->bounding_radius * 2.0f))
              {
                continue;
              }
            }
            if (!portal_door_open(door))
            {
              sections_mark_visible(next);
            }
            break;
          }

        }
      }
      i++;
      if (i < door_portal_count)
      {
        goto portal_loop;
      }
    }
    while (0);
  }
  if (((controlled_actor != 0) && (!cinematic_mode_get())) && ((*((int *) (((char *) controlled_actor) + 0x16c))) != 31))
  {
    world_sections[*((int *) (((char *) controlled_actor) + 0x16c))].flags |= 0x2;
  }
  if (((--sections_mark_depth) == 0) && (game_state != 6))
  {
    int unload;
    for (unload = 30 - 1; unload != (-1); unload--)
    {
      if ((world_sections[unload].loaded != 0) && (world_sections[unload].flags & 0x1))
      {
        section_unload(unload);
      }
    }

  }
}
