/* door_register_portal: decomp-permuter's try (2026-11-13): 46 words differ from the original's, where src/door_register_portal.c has 56.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void door_register_portal(Actor *door)
{
  DoorPortalData *data = (DoorPortalData *) (((char *) door) + 0x168);
  char new_var;
  DoorPortal *slot = &door_portals[door_portal_count];
  int key;
  int a;
  int i;
  i = 0;
  if (door_portal_count > 0)
  {
    key = data->key;
    a = data->section_a;
    next:
    if ((door_portals[i].key == key) && (((door_portals[i].section_a == a) && (door_portals[i].section_b == data->section_b)) || ((door_portals[i].section_a == data->section_b) && (door_portals[i].section_b == a))))
    {
      slot->doors[slot->door_count++] = door;
      return;
    }

    i++;
    if (i < door_portal_count)
    {
      goto next;
    }
    slot->section_a = a;
  }
  else
  {
    key = data->key;
    a = data->section_a;
    slot->section_a = a;
  }
  slot->door_count = 1;
  slot->section_b = data->section_b;
  new_var = data->alt_b;
  slot->key = key;
  slot->trigger = data->trigger;
  slot->alt_a = data->alt_a;
  slot->doors[0] = door;
  door_portal_count = door_portal_count + 1;
  slot->alt_b = new_var;
}
