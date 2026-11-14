/* scriptent_make_room_under_cap: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/scriptent_make_room_under_cap.c has 9.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int scriptent_make_room_under_cap(void)
{
  char scratch[16];
  Actor *creature;
  char *data;
  char ok;
  scriptent_far_list_reset(scratch);
  for (creature = kind_lists[7].first; creature; creature = creature->next_of_kind)
  {
    if (!((creature_spawned_count + spawn_list_length) > (((creature_cap - 4) > 3) ? (creature_cap - 4) : (4))))
    {
      return 1;
    }
    data = ((char *) creature) + 0x168;
    if (*((int *) (data + 16)))
    {
      if (((!(world_sections[*((int *) (data + 4))].flags & 0x8)) && ((*((int *) (data + 4))) != (-1))) && ((*((int *) (((char *) creature) + 0x270))) != 0xb8000001))
      {
        if (!(*((int *) (data + 208))))
        {
          scriptent_free_children(creature);
          if (1)
          {
            actor_free(creature);
            creature_spawned_count--;
          }
        }
      }
      else
      {
        scriptent_far_list_insert(scratch, creature);
      }
    }
  }

  ok = (creature_spawned_count + spawn_list_length) < creature_cap;
  if (!ok)
  {
    scriptent_free_farthest(scratch);
    ok = (creature_spawned_count + spawn_list_length) < creature_cap;
  }
  if (ok)
  {
    return 1;
    return 0;
  }
}
